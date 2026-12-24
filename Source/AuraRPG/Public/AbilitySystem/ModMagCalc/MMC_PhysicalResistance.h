// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "MMC_PhysicalResistance.generated.h"

UCLASS()
class AURARPG_API UMMC_PhysicalResistance : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()
	
public:
	UMMC_PhysicalResistance();
	
#pragma region Magnitude Calculation
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
#pragma endregion
	
private:
#pragma region Attribute Capture
	FGameplayEffectAttributeCaptureDefinition ResilienceDef;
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
