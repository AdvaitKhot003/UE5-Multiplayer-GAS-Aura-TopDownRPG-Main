// No Copyright.

#include "AbilitySystem/Abilities/DamageGameplayAbility.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"

#pragma region Damage
FGameplayEffectSpecHandle UDamageGameplayAbility::MakeDamageEffectSpecHandle(const UObject* SourceObject) const
{
	if (!DamageEffectClass) return FGameplayEffectSpecHandle();
	
	const UAbilitySystemComponent* AbilitySystemComponent = GetAbilitySystemComponentFromActorInfo();
	if (!AbilitySystemComponent) return FGameplayEffectSpecHandle();
	
	FGameplayEffectContextHandle EffectContextHandle = AbilitySystemComponent->MakeEffectContext();
	EffectContextHandle.SetAbility(this);
	EffectContextHandle.AddSourceObject(SourceObject);
	
	const int32 AbilityLevel = GetAbilityLevel();
	
	FGameplayEffectSpecHandle SpecHandle =
		AbilitySystemComponent->MakeOutgoingSpec(DamageEffectClass, AbilityLevel, EffectContextHandle);
	if (!SpecHandle.IsValid()) return FGameplayEffectSpecHandle();
	
	for (const auto& DamagePair : DamageTypes)
	{
		if (!DamagePair.Key.IsValid()) continue;
		
		const float ScaledDamage = DamagePair.Value.GetValueAtLevel(AbilityLevel);
		UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, DamagePair.Key, ScaledDamage);
	}
	
	return SpecHandle;
}
#pragma endregion
