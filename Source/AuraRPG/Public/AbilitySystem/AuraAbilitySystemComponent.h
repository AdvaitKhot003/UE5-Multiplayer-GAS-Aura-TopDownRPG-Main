// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AuraAbilitySystemComponent.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FGameplayEffectAssetTagsDelegate, const FGameplayTagContainer&);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class AURARPG_API UAuraAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()
	
public:
#pragma region Initialization
	void InitAbilityActorInfoSet();
#pragma endregion
	
#pragma region Ability Input
	void OnAbilityInputPressed(const FGameplayTag& InInputTag);
	void OnAbilityInputHeld(const FGameplayTag& InInputTag);
	void OnAbilityInputReleased(const FGameplayTag& InInputTag);
#pragma endregion
	
#pragma region Delegates
	FGameplayEffectAssetTagsDelegate GameplayEffectAssetTagsDelegate;
#pragma endregion
	
private:
#pragma region GameplayEffect Callbacks
	UFUNCTION(Client, Reliable)
	void ClientEffectApplied(UAbilitySystemComponent* AbilitySystemComponent,
		const FGameplayEffectSpec& EffectSpec, FActiveGameplayEffectHandle ActiveEffectHandle);
#pragma endregion
};
