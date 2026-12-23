// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "AuraGameplayAbility.h"
#include "GameplayTagContainer.h"
#include "DamageGameplayAbility.generated.h"

class UGameplayEffect;

UCLASS()
class AURARPG_API UDamageGameplayAbility : public UAuraGameplayAbility
{
	GENERATED_BODY()
	
protected:
#pragma region Damage
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Damage")
	TSubclassOf<UGameplayEffect> DamageEffectClass;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Damage", meta = (Categories = "Damage"))
	TMap<FGameplayTag, FScalableFloat> DamageTypes;
	
	FGameplayEffectSpecHandle MakeDamageEffectSpecHandle(const UObject* SourceObject) const;
#pragma endregion
};
