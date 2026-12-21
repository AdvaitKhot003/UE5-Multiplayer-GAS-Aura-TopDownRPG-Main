#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemGlobals.h"
#include "AuraAbilitySystemGlobals.generated.h"

UCLASS()
class AURARPG_API UAuraAbilitySystemGlobals : public UAbilitySystemGlobals
{
	GENERATED_BODY()
	
public:
#pragma region Overrides
	virtual FGameplayEffectContext* AllocGameplayEffectContext() const override;
#pragma endregion
};
