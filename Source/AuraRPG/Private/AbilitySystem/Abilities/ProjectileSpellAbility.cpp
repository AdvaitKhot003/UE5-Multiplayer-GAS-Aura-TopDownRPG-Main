// No Copyright.

#include "AbilitySystem/Abilities/ProjectileSpellAbility.h"
#include "Actor/ProjectileActorBase.h"
#include "Interface/CombatInterface.h"
#include "AbilitySystemComponent.h"
#include "GameplayTags/AuraGameplayTags.h"

void UProjectileSpellAbility::SpawnProjectile(const FVector& ProjectileTargetLocation) const
{
	if (!ensure(ProjectileActorClass)) return;
	
	const bool bIsServer = HasAuthority(&CurrentActivationInfo);
	if (!bIsServer && !IsLocallyControlled()) return; // only the server and the local client spawn
	
	const ICombatInterface* CombatInterface = Cast<ICombatInterface>(GetAvatarActorFromActorInfo());
	if (!CombatInterface) return;
	
	const FVector SocketLocation = CombatInterface->GetCombatWeaponSocketLocation();
	FRotator Direction = (ProjectileTargetLocation - SocketLocation).Rotation();
	Direction.Pitch = 0.f;
	
	FTransform SpawnTransform;
	SpawnTransform.SetLocation(SocketLocation);
	SpawnTransform.SetRotation(Direction.Quaternion());
	
	AProjectileActorBase* Projectile = GetWorld()->SpawnActorDeferred<AProjectileActorBase>(ProjectileActorClass,
		SpawnTransform, GetOwningActorFromActorInfo(), Cast<APawn>(GetAvatarActorFromActorInfo()),
		ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn);
	
	if (!Projectile) return;
	Projectile->bIsClient = !bIsServer; // set before FinishSpawning so BeginPlay sees it
	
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

FGameplayEffectSpecHandle UProjectileSpellAbility::MakeDamageEffectSpecHandle(const UObject* SourceObject) const
{
	if (!ensure(DamageEffectClass)) return FGameplayEffectSpecHandle();
	
	const UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo();
	if (!SourceASC) return FGameplayEffectSpecHandle();
	
	FGameplayEffectContextHandle EffectContextHandle = SourceASC->MakeEffectContext();
	EffectContextHandle.SetAbility(this);
	EffectContextHandle.AddSourceObject(SourceObject);
	
	FGameplayEffectSpecHandle SpecHandle =
		SourceASC->MakeOutgoingSpec(DamageEffectClass, GetAbilityLevel(), EffectContextHandle);
	if (!SpecHandle.IsValid()) return FGameplayEffectSpecHandle();
	
	const float ScaledDamage = Damage.GetValueAtLevel(GetAbilityLevel());
	const FGameplayTag& DamageTag = AuraGameplayTags::Damage_Fire;
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, DamageTag, ScaledDamage);
	
	return SpecHandle;
}
