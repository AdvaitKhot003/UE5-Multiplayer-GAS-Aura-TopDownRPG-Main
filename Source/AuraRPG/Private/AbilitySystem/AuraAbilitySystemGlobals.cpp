// No Copyright.

#include "AbilitySystem/AuraAbilitySystemGlobals.h"
#include "Types/AuraAbilityTypes.h"

#pragma region Overrides
FGameplayEffectContext* UAuraAbilitySystemGlobals::AllocGameplayEffectContext() const
{
	return new FAuraGameplayEffectContext();
}
#pragma endregion
