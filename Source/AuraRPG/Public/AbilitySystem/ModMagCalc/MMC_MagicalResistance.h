// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "MMC_MagicalResistance.generated.h"

UCLASS()
class AURARPG_API UMMC_MagicalResistance : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()
	
public:
	UMMC_MagicalResistance();
	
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
	float Coefficient = 0.25f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|MMC")
	float PostMultiplyAdditive = 0.f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|MMC")
	float ResistancePerLevel = 0.5f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|MMC")
	float MaxResistance = 75.f;
#pragma endregion
};
