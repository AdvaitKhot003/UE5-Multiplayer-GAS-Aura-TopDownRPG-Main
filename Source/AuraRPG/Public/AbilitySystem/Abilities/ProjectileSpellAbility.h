// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "DamageGameplayAbility.h"
#include "ProjectileSpellAbility.generated.h"

class AProjectileActorBase;

UCLASS()
class AURARPG_API UProjectileSpellAbility : public UDamageGameplayAbility
{
	GENERATED_BODY()
	
protected:
#pragma region Projectile
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Projectile")
	TSubclassOf<AProjectileActorBase> ProjectileActorClass;
	
	void SpawnProjectile(const FVector& ProjectileTargetLocation) const;
#pragma endregion
};
