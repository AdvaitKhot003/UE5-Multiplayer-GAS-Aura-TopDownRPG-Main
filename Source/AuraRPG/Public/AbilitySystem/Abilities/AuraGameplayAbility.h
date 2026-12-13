// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "AuraGameplayAbility.generated.h"

UCLASS()
class AURARPG_API UAuraGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()
	
public:
#pragma region Input Configuration
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Input", meta = (Categories = "Input"))
	FGameplayTag StartupAbilityInputTag;
#pragma endregion
};
