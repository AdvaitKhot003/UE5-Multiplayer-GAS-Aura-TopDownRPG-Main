// No Copyright.

#include "AbilitySystem/ModMagCalc/MMC_PhysicalResistance.h"

#include "AbilitySystem/AuraAttributeSet.h"
#include "Interface/CombatInterface.h"

UMMC_PhysicalResistance::UMMC_PhysicalResistance()
{
	ResilienceDef.AttributeToCapture = UAuraAttributeSet::GetResilienceAttribute();
	ResilienceDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Target;
	ResilienceDef.bSnapshot = false;
	
	RelevantAttributesToCapture.Add(ResilienceDef);
}

#pragma region Magnitude Calculation
float UMMC_PhysicalResistance::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const FGameplayTagContainer* SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	const FGameplayTagContainer* TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();
	
	FAggregatorEvaluateParameters EvaluateParameters;
	EvaluateParameters.SourceTags = SourceTags;
	EvaluateParameters.TargetTags = TargetTags;
	
	float Resilience = 0.f;
	GetCapturedAttributeMagnitude(ResilienceDef, Spec, EvaluateParameters, Resilience);
	Resilience = FMath::Max<float>(Resilience, 0.f);
	
	const ICombatInterface* CombatInterface = Cast<ICombatInterface>(Spec.GetContext().GetSourceObject());
	if (!CombatInterface) return 0.f;
	
	const int32 CharacterLevel = CombatInterface->GetCharacterLevel();
	const float Base = (Resilience + PreMultiplyAdditive) * Coefficient + PostMultiplyAdditive;
	return FMath::Clamp(Base + CharacterLevel * ResistancePerLevel, 0.f, MaxResistance);
}
#pragma endregion
