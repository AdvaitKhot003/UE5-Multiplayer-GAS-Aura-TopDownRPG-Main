// No Copyright.

#include "AbilitySystem/ModMagCalc/MMC_MagicalResistance.h"

#include "AbilitySystem/AuraAttributeSet.h"
#include "Interface/CombatInterface.h"

UMMC_MagicalResistance::UMMC_MagicalResistance()
{
	IntelligenceDef.AttributeToCapture = UAuraAttributeSet::GetIntelligenceAttribute();
	IntelligenceDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Target;
	IntelligenceDef.bSnapshot = false;
	
	RelevantAttributesToCapture.Add(IntelligenceDef);
}

#pragma region Magnitude Calculation
float UMMC_MagicalResistance::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const FGameplayTagContainer* SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	const FGameplayTagContainer* TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();
	
	FAggregatorEvaluateParameters EvaluateParameters;
	EvaluateParameters.SourceTags = SourceTags;
	EvaluateParameters.TargetTags = TargetTags;
	
	float Intelligence = 0.f;
	GetCapturedAttributeMagnitude(IntelligenceDef, Spec, EvaluateParameters, Intelligence);
	Intelligence = FMath::Max<float>(Intelligence, 0.f);
	
	const ICombatInterface* CombatInterface = Cast<ICombatInterface>(Spec.GetContext().GetSourceObject());
	if (!CombatInterface) return 0.f;
	
	const int32 CharacterLevel = CombatInterface->GetCharacterLevel();
	const float Base = (Intelligence + PreMultiplyAdditive) * Coefficient + PostMultiplyAdditive;
	return FMath::Clamp(Base + CharacterLevel * ResistancePerLevel, 0.f, MaxResistance);
}
#pragma endregion
