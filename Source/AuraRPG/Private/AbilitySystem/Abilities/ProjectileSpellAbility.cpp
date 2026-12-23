// No Copyright.

#include "AbilitySystem/Abilities/ProjectileSpellAbility.h"

#include "Actor/ProjectileActorBase.h"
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
