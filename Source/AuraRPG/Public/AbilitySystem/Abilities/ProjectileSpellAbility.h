// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "AuraGameplayAbility.h"
#include "ProjectileSpellAbility.generated.h"

class AProjectileActorBase;
class UGameplayEffect;

UCLASS()
class AURARPG_API UProjectileSpellAbility : public UAuraGameplayAbility
{
	GENERATED_BODY()
	
protected:
#pragma region Projectile
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Projectile")
	TSubclassOf<AProjectileActorBase> ProjectileActorClass;
	
	void SpawnProjectile(const FVector& ProjectileTargetLocation) const;
#pragma endregion
	
#pragma region Damage
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aura|Damage")
	TSubclassOf<UGameplayEffect> DamageEffectClass;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aura|Damage")
	FScalableFloat Damage = 25.f;
	
	FGameplayEffectSpecHandle MakeDamageEffectSpecHandle(const UObject* SourceObject) const;
#pragma endregion
};
