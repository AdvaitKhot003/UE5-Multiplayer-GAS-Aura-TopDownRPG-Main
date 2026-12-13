// No Copyright.

#include "AbilitySystem/Abilities/ProjectileSpellAbility.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"

#include "Actor/ProjectileActorBase.h"
#include "GameplayTags/AuraGameplayTags.h"
#include "Interface/CombatInterface.h"

#pragma region Projectile
void UProjectileSpellAbility::SpawnProjectile(const FVector& ProjectileTargetLocation) const
{
	if (!ProjectileActorClass) return;
	
	const bool bIsServer = HasAuthority(&CurrentActivationInfo);
	if (!bIsServer && !IsLocallyControlled()) return;
	
	const ICombatInterface* CombatInterface = Cast<ICombatInterface>(GetAvatarActorFromActorInfo());
	if (!CombatInterface) return;
	
	const FVector SocketLocation = CombatInterface->GetCombatWeaponSocketLocation();
	FRotator Direction = (ProjectileTargetLocation - SocketLocation).Rotation();
	Direction.Pitch = 0.f;
	
	FTransform SpawnTransform;
	SpawnTransform.SetLocation(SocketLocation);
	SpawnTransform.SetRotation(Direction.Quaternion());
	
	UWorld* World = GetWorld();
	if (!World) return;
	
	AProjectileActorBase* Projectile = World->SpawnActorDeferred<AProjectileActorBase>(ProjectileActorClass,
		SpawnTransform, GetOwningActorFromActorInfo(), Cast<APawn>(GetAvatarActorFromActorInfo()),
		ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn);
	
	if (!Projectile) return;
	Projectile->bIsClient = !bIsServer;
	
	if (Projectile->bIsClient)
	{
		Projectile->SetReplicates(false);
		Projectile->SetReplicateMovement(false);
	}
	else
	{
		Projectile->DamageEffectSpecHandle = MakeDamageEffectSpecHandle(Projectile);
	}
	
	Projectile->FinishSpawning(SpawnTransform);
}
#pragma endregion

#pragma region Damage
FGameplayEffectSpecHandle UProjectileSpellAbility::MakeDamageEffectSpecHandle(const UObject* SourceObject) const
{
	if (!DamageEffectClass) return FGameplayEffectSpecHandle();
	
	const UAbilitySystemComponent* AbilitySystemComponent = GetAbilitySystemComponentFromActorInfo();
	if (!AbilitySystemComponent) return FGameplayEffectSpecHandle();
	
	FGameplayEffectContextHandle EffectContextHandle = AbilitySystemComponent->MakeEffectContext();
	EffectContextHandle.SetAbility(this);
	EffectContextHandle.AddSourceObject(SourceObject);
	
	FGameplayEffectSpecHandle SpecHandle =
		AbilitySystemComponent->MakeOutgoingSpec(DamageEffectClass, GetAbilityLevel(), EffectContextHandle);
	if (!SpecHandle.IsValid()) return FGameplayEffectSpecHandle();
	
	const float ScaledDamage = Damage.GetValueAtLevel(GetAbilityLevel());
	const FGameplayTag& DamageTag = AuraGameplayTags::Damage_Fire;
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, DamageTag, ScaledDamage);
	
	return SpecHandle;
}
#pragma endregion
