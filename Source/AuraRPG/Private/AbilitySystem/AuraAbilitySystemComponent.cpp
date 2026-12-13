// No Copyright.

#include "AbilitySystem/AuraAbilitySystemComponent.h"

#pragma region Initialization
void UAuraAbilitySystemComponent::InitAbilityActorInfoSet()
{
	if (OnGameplayEffectAppliedDelegateToSelf.IsBoundToObject(this)) return;
	OnGameplayEffectAppliedDelegateToSelf.AddUObject(this, &UAuraAbilitySystemComponent::ClientEffectApplied);
}
#pragma endregion

#pragma region Ability Input
void UAuraAbilitySystemComponent::OnAbilityInputPressed(const FGameplayTag& InInputTag)
{
	if (!InInputTag.IsValid()) return;
	
	ABILITYLIST_SCOPE_LOCK();
	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (!AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(InInputTag)) continue;
		AbilitySpecInputPressed(AbilitySpec);
		
		if (AbilitySpec.IsActive())
		{
			const UGameplayAbility* AbilityInstance = AbilitySpec.GetPrimaryInstance();
			if (!AbilityInstance) continue;
			
			InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputPressed, AbilitySpec.Handle,
				AbilityInstance->GetCurrentActivationInfo().GetActivationPredictionKey());
		}
	}
}

void UAuraAbilitySystemComponent::OnAbilityInputHeld(const FGameplayTag& InInputTag)
{
	if (!InInputTag.IsValid()) return;
	
	ABILITYLIST_SCOPE_LOCK();
	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (!AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(InInputTag)) continue;
		AbilitySpecInputPressed(AbilitySpec);
		
		if (!AbilitySpec.IsActive())
		{
			TryActivateAbility(AbilitySpec.Handle);
		}
	}
}

void UAuraAbilitySystemComponent::OnAbilityInputReleased(const FGameplayTag& InInputTag)
{
	if (!InInputTag.IsValid()) return;
	
	ABILITYLIST_SCOPE_LOCK();
	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (!AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(InInputTag)) continue;
		AbilitySpecInputReleased(AbilitySpec);
		
		if (AbilitySpec.IsActive())
		{
			const UGameplayAbility* AbilityInstance = AbilitySpec.GetPrimaryInstance();
			if (!AbilityInstance) continue;
			
			InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputReleased, AbilitySpec.Handle,
				AbilityInstance->GetCurrentActivationInfo().GetActivationPredictionKey());
		}
	}
}
#pragma endregion

#pragma region GameplayEffect Callbacks
void UAuraAbilitySystemComponent::ClientEffectApplied_Implementation(UAbilitySystemComponent* AbilitySystemComponent,
	const FGameplayEffectSpec& EffectSpec, FActiveGameplayEffectHandle ActiveEffectHandle)
{
	FGameplayTagContainer AssetTags;
	EffectSpec.GetAllAssetTags(AssetTags);
	if (AssetTags.IsEmpty()) return;
	
	GameplayEffectAssetTagsDelegate.Broadcast(AssetTags);
}
#pragma endregion
