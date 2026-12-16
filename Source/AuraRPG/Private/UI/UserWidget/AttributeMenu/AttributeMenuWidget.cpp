// No Copyright.

#include "UI/UserWidget/AttributeMenu/AttributeMenuWidget.h"

#include "AbilitySystem/AuraAbilitySystemLibrary.h"
#include "Components/Image.h"
#include "UI/UserWidget/Button/ButtonWidget.h"
#include "UI/WidgetController/AttributeMenuWidgetController.h"

#pragma region Overrides
void UAttributeMenuWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	
	if (!Image_Background || !Image_Border) return;
	
	Image_Background->SetBrush(BackgroundBrush);
	Image_Border->SetBrush(BorderBrush);
}

void UAttributeMenuWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	if (CloseButtonWidget)
	{
		CloseButtonWidget->OnButtonClicked.AddUObject(this, &ThisClass::OnCloseButtonClicked);
	}
	
	UAttributeMenuWidgetController* Controller = UAuraAbilitySystemLibrary::GetAttributeMenuWidgetController(this);
	if (!Controller) return;
	SetWidgetController(Controller);
}

void UAttributeMenuWidget::NativeDestruct()
{
	OnAttributeMenuClosed.Broadcast();
	Super::NativeDestruct();
}

void UAttributeMenuWidget::WidgetControllerSet_Implementation()
{
	if (!WidgetController) return;
	
	AttributeMenuWidgetController = Cast<UAttributeMenuWidgetController>(WidgetController);
	if (!AttributeMenuWidgetController) return;
	AttributeMenuWidgetController->BroadcastInitialValues();
}
#pragma endregion

#pragma region Callbacks
void UAttributeMenuWidget::OnCloseButtonClicked()
{
	RemoveFromParent();
}
#pragma endregion
