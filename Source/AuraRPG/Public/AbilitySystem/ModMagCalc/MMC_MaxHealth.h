// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "MMC_MaxHealth.generated.h"

UCLASS()
class AURARPG_API UMMC_MaxHealth : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()
	
public:
	UMMC_MaxHealth();
	
#pragma region Magnitude Calculation
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
#pragma endregion
	
private:
#pragma region Attribute Capture
	FGameplayEffectAttributeCaptureDefinition VigorDef;
#pragma endregion
	
#pragma region MMC Defaults
	UPROPERTY(EditDefaultsOnly, Category = "Aura|MMC")
	float PreMultiplyAdditive = 0.f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|MMC")
	float Coefficient = 2.5f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|MMC")
	float PostMultiplyAdditive = 72.5f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|MMC")
	float HealthPerLevel = 10.f;
#pragma endregion
};
