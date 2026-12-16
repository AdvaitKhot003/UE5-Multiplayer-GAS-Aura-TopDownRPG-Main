// No Copyright.

#include "UI/UserWidget/AttributeMenu/TextValueRowWidget.h"

#include "AbilitySystem/AuraAbilitySystemLibrary.h"
#include "Components/TextBlock.h"
#include "Data/AuraAttributeInfoDataAsset.h"
#include "UI/UserWidget/AttributeMenu/ValueWidget.h"
#include "UI/WidgetController/AttributeMenuWidgetController.h"

#pragma region Overrides
void UTextValueRowWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	UAttributeMenuWidgetController* Controller = UAuraAbilitySystemLibrary::GetAttributeMenuWidgetController(this);
	if (!Controller) return;
	SetWidgetController(Controller);
}

void UTextValueRowWidget::WidgetControllerSet_Implementation()
{
	if (!WidgetController) return;
	
	AttributeMenuWidgetController = Cast<UAttributeMenuWidgetController>(WidgetController);
	if (!AttributeMenuWidgetController) return;
	AttributeMenuWidgetController->OnAttributeInfoChangeDelegate.AddUObject(this, &ThisClass::AttributeInfoChangeReceived);
}
#pragma endregion

#pragma region Attribute Info
void UTextValueRowWidget::AttributeInfoChangeReceived(const FAuraAttributeInfo& AttributeInfo) const
{
	if (!AttributeInfo.AttributeTag.MatchesTagExact(AttributeTag)) return;
	SetAttributeNameAndValue(AttributeInfo.AttributeName, AttributeInfo.AttributeValue);
}

void UTextValueRowWidget::SetAttributeNameAndValue(const FText& AttributeName, float AttributeValue) const
{
	if (TextBlock_Attribute && !AttributeName.IsEmpty())
	{
		TextBlock_Attribute->SetText(AttributeName);
	}
	
	if (ValueWidget)
	{
		ValueWidget->SetAttributeValue(AttributeValue);
	}
}
#pragma endregion
