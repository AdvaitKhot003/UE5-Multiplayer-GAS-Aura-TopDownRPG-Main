// No Copyright.

#include "UI/WidgetController/AttributeMenuWidgetController.h"

#include "AbilitySystem/AuraAttributeSet.h"
#include "Data/AuraAttributeInfoDataAsset.h"

#pragma region Overrides
void UAttributeMenuWidgetController::BroadcastInitialValues()
{
	const UAuraAttributeSet* AuraAttributeSet = Cast<UAuraAttributeSet>(AttributeSet);
	if (!AuraAttributeSet || !AttributeInfoDataAsset) return;
	
	for (const auto& Pair : AuraAttributeSet->TagsToAttributes)
	{
		BroadcastAttributeInfo(Pair.Key, Pair.Value().GetNumericValue(AuraAttributeSet));
	}
}

void UAttributeMenuWidgetController::BindCallbackToDependencies()
{
	const UAuraAttributeSet* AuraAttributeSet = Cast<UAuraAttributeSet>(AttributeSet);
	if (!AuraAttributeSet || !AbilitySystemComponent || !AttributeInfoDataAsset) return;
	
	for (const auto& Pair : AuraAttributeSet->TagsToAttributes)
	{
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(Pair.Value()).AddWeakLambda(
			this, [this, AttributeTag = Pair.Key](const FOnAttributeChangeData& Data){
				BroadcastAttributeInfo(AttributeTag, Data.NewValue);
		});
	}
}
#pragma endregion

#pragma region Attribute Data
void UAttributeMenuWidgetController::BroadcastAttributeInfo(const FGameplayTag& AttributeTag, float NewValue) const
{
	if (!AttributeInfoDataAsset) return;
	
	FAuraAttributeInfo AttributeInfo = AttributeInfoDataAsset->FindAttributeInfoByTag(AttributeTag);
	AttributeInfo.AttributeValue = NewValue;
	OnAttributeInfoChangeDelegate.Broadcast(AttributeInfo);
}
#pragma endregion
