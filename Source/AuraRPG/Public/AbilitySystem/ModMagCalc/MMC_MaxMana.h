// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "MMC_MaxMana.generated.h"

UCLASS()
class AURARPG_API UMMC_MaxMana : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()
	
public:
	UMMC_MaxMana();
	
#pragma region Magnitude Calculation
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
#pragma endregion
	
private:
#pragma region Attribute Capture
	FGameplayEffectAttributeCaptureDefinition IntelligenceDef;
#pragma endregion
	
#pragma region MMC Defaults
	UPROPERTY(EditDefaultsOnly, Category = "Aura|MMC")
	float PreMultiplyAdditive = 0.f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|MMC")
	float Coefficient = 2.f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|MMC")
	float PostMultiplyAdditive = 60.f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|MMC")
	float ManaPerLevel = 10.f;
#pragma endregion
};
