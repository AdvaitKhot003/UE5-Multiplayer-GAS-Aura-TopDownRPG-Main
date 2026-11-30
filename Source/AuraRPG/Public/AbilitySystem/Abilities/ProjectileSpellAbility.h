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
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Projectile")
	TSubclassOf<AProjectileActorBase> ProjectileActorClass;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aura|Damage")
	TSubclassOf<UGameplayEffect> DamageEffectClass;
	
	void SpawnProjectile(const FVector& ProjectileTargetLocation) const;
	
	FGameplayEffectSpecHandle MakeDamageEffectSpecHandle(const UObject* SourceObject) const;
};
