// No Copyright.

#include "AbilitySystem/ExecCalc/ExecCalc_Damage.h"

#include "AbilitySystemComponent.h"

#include "AbilitySystem/AuraAbilitySystemLibrary.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "GameplayTags/AuraGameplayTags.h"
#include "Interface/CombatInterface.h"

#pragma region Attribute Capture
namespace
{
	struct FAuraDamageStatics
	{
		DECLARE_ATTRIBUTE_CAPTUREDEF(Armor);
		DECLARE_ATTRIBUTE_CAPTUREDEF(BlockChance);
		DECLARE_ATTRIBUTE_CAPTUREDEF(ArmorPenetration);
		DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitChance);
		DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitDamage);
		DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitResistance);
		
		FAuraDamageStatics()
		{
			DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, Armor, Target, false);
			DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, BlockChance, Target, false);
			DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, ArmorPenetration, Source, false);
			DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, CriticalHitChance, Source, false);
			DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, CriticalHitDamage, Source, false);
			DEFINE_ATTRIBUTE_CAPTUREDEF(UAuraAttributeSet, CriticalHitResistance, Target, false);
		}
	};
	
	const FAuraDamageStatics& DamageStatics()
	{
		static FAuraDamageStatics DStatics;
		return DStatics;
	}
}
#pragma endregion

#pragma region Constructor
UExecCalc_Damage::UExecCalc_Damage()
{
	RelevantAttributesToCapture.Add(DamageStatics().ArmorDef);
	RelevantAttributesToCapture.Add(DamageStatics().BlockChanceDef);
	RelevantAttributesToCapture.Add(DamageStatics().ArmorPenetrationDef);
	RelevantAttributesToCapture.Add(DamageStatics().CriticalHitChanceDef);
	RelevantAttributesToCapture.Add(DamageStatics().CriticalHitDamageDef);
	RelevantAttributesToCapture.Add(DamageStatics().CriticalHitResistanceDef);
}
#pragma endregion

#pragma region Overrides
void UExecCalc_Damage::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams,
	FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	const UAbilitySystemComponent* SourceAbilitySystemComp = ExecutionParams.GetSourceAbilitySystemComponent();
	const UAbilitySystemComponent* TargetAbilitySystemComp = ExecutionParams.GetTargetAbilitySystemComponent();
	
	const AActor* SourceAvatarActor = SourceAbilitySystemComp ? SourceAbilitySystemComp->GetAvatarActor() : nullptr;
	const AActor* TargetAvatarActor = TargetAbilitySystemComp ? TargetAbilitySystemComp->GetAvatarActor() : nullptr;
	const UObject* WorldContextObject = SourceAvatarActor ? SourceAvatarActor : TargetAvatarActor;
	
	const ICombatInterface* SourceCombatInterface = Cast<ICombatInterface>(SourceAvatarActor);
	const ICombatInterface* TargetCombatInterface = Cast<ICombatInterface>(TargetAvatarActor);
	
	const float SourceLevel = SourceCombatInterface ? static_cast<float>(SourceCombatInterface->GetCharacterLevel()) : 1.f;
	const float TargetLevel = TargetCombatInterface ? static_cast<float>(TargetCombatInterface->GetCharacterLevel()) : 1.f;
	
	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();
	FGameplayEffectContextHandle EffectContextHandle = Spec.GetContext();
	const FGameplayTagContainer* SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	const FGameplayTagContainer* TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();
	
	FAggregatorEvaluateParameters EvaluationParameters;
	EvaluationParameters.SourceTags = SourceTags;
	EvaluationParameters.TargetTags = TargetTags;
	
	float Damage = 0.f;
	const FGameplayTag DamageTypeTags[] =
	{
		AuraGameplayTags::Damage_Fire,
		AuraGameplayTags::Damage_Lightning,
	};
	
	for (const FGameplayTag& DamageTypeTag : DamageTypeTags)
	{
		Damage += Spec.GetSetByCallerMagnitude(DamageTypeTag, false, 0.f);
	}
	
#pragma region Block Chance Calculations
	float TargetBlockChance = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(
		DamageStatics().BlockChanceDef, EvaluationParameters, TargetBlockChance);
	TargetBlockChance = FMath::Max<float>(TargetBlockChance, 0.f);
	
	const bool bBlocked = (TargetBlockChance > 0.f) && (FMath::FRandRange(0.f, 100.f) <= TargetBlockChance);
	UAuraAbilitySystemLibrary::SetIsBlockedHit(EffectContextHandle, bBlocked);
	Damage = bBlocked ? Damage * 0.5f : Damage;
#pragma endregion
	
#pragma region Armor & Armor Penetration Calculations
	float TargetArmor = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(
		DamageStatics().ArmorDef, EvaluationParameters, TargetArmor);
	TargetArmor = FMath::Max<float>(TargetArmor, 0.f);
	
	float SourceArmorPenetration = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(
		DamageStatics().ArmorPenetrationDef, EvaluationParameters, SourceArmorPenetration);
	SourceArmorPenetration = FMath::Max<float>(SourceArmorPenetration, 0.f);
	
	const float ArmorPenetrationCoefficient =
		UAuraAbilitySystemLibrary::GetArmorPenetrationCoefficient(WorldContextObject, SourceLevel);
	
	const float EffectiveArmorCoefficient =
		UAuraAbilitySystemLibrary::GetEffectiveArmorCoefficient(WorldContextObject, TargetLevel);
	
	const float EffectiveArmor = TargetArmor * FMath::Clamp(
		100.f - (SourceArmorPenetration * ArmorPenetrationCoefficient), 0.f, 100.f) / 100.f;
	
	Damage *= FMath::Clamp(
		100.f - (EffectiveArmor * EffectiveArmorCoefficient), 0.f, 100.f) / 100.f;
#pragma endregion
	
#pragma region Critical Hit Calculations
	float SourceCriticalHitChance = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(
		DamageStatics().CriticalHitChanceDef, EvaluationParameters, SourceCriticalHitChance);
	SourceCriticalHitChance = FMath::Max<float>(SourceCriticalHitChance, 0.f);
	
	float SourceCriticalHitDamage = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(
		DamageStatics().CriticalHitDamageDef, EvaluationParameters, SourceCriticalHitDamage);
	SourceCriticalHitDamage = FMath::Max<float>(SourceCriticalHitDamage, 0.f);
	
	float TargetCriticalHitResistance = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(
		DamageStatics().CriticalHitResistanceDef, EvaluationParameters, TargetCriticalHitResistance);
	TargetCriticalHitResistance = FMath::Max<float>(TargetCriticalHitResistance, 0.f);
	
	const float CriticalHitResistanceCoefficient =
		UAuraAbilitySystemLibrary::GetCriticalHitResistanceCoefficient(WorldContextObject, TargetLevel);
	
	const float EffectiveCriticalHitChance = FMath::Clamp(
		SourceCriticalHitChance - TargetCriticalHitResistance * CriticalHitResistanceCoefficient, 0.f, 100.f);
	
	const bool bCriticalHit = EffectiveCriticalHitChance > 0.f &&
		FMath::FRandRange(0.f, 100.f) <= EffectiveCriticalHitChance;
	UAuraAbilitySystemLibrary::SetIsCriticalHit(EffectContextHandle, bCriticalHit);
	
	Damage = bCriticalHit ? (2.f * Damage + SourceCriticalHitDamage) : Damage;
#pragma endregion
	
#pragma region Output
	if (Damage > 0.f)
	{
		const FGameplayModifierEvaluatedData EvaluatedData(
			UAuraAttributeSet::GetIncomingDamageAttribute(), EGameplayModOp::Additive, Damage);
		OutExecutionOutput.AddOutputModifier(EvaluatedData);
	}
#pragma endregion
}
#pragma endregion
