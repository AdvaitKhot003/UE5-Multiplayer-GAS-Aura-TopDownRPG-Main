// No Copyright.

#include "UI/UserWidget/Overlay/OverlayWidget.h"

#include "Blueprint/WidgetLayoutLibrary.h"
#include "UI/UserWidget/AttributeMenu/AttributeMenuWidget.h"
#include "UI/UserWidget/Button/ButtonWidget.h"
#include "UI/UserWidget/Overlay/Message/MessageWidget.h"
#include "UI/UserWidget/ProgressBar/GlobeProgressBarWidget.h"
#include "UI/WidgetController/OverlayWidgetController.h"

#pragma region Overrides
void UOverlayWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	if (!AttributeMenuButtonWidget) return;
	AttributeMenuButtonWidget->OnButtonClicked.AddUObject(this, &ThisClass::OnAttributeMenuButtonClicked);
}

void UOverlayWidget::WidgetControllerSet_Implementation()
{
	if (!WidgetController) return;
	
	OverlayWidgetController = Cast<UOverlayWidgetController>(WidgetController);
	if (!OverlayWidgetController || !HealthGlobeWidget || !ManaGlobeWidget) return;
	
	HealthGlobeWidget->SetWidgetController(OverlayWidgetController);
	ManaGlobeWidget->SetWidgetController(OverlayWidgetController);
	
	OverlayWidgetController->UIMessageWidgetRowDelegate.AddUObject(this, &ThisClass::UIMessageWidgetRowReceived);
}
#pragma endregion

#pragma region Attribute Menu
void UOverlayWidget::OnAttributeMenuButtonClicked()
{
	if (!AttributeMenuWidgetClass) return;
	
	if (!AttributeMenuWidget)
	{
		AttributeMenuWidget = CreateWidget<UAttributeMenuWidget>(GetOwningPlayer(), AttributeMenuWidgetClass);
		if (!AttributeMenuWidget) return;
		
		AttributeMenuWidget->OnAttributeMenuClosed.AddUObject(this, &ThisClass::OnAttributeMenuClosed);
		AttributeMenuWidget->SetPadding(AttributeMenuPadding);
	}
	
	if (!AttributeMenuWidget->IsInViewport())
	{
		AttributeMenuWidget->AddToViewport();
		if (AttributeMenuButtonWidget) AttributeMenuButtonWidget->SetIsEnabled(false);
	}
}

void UOverlayWidget::OnAttributeMenuClosed() const
{
	if (!AttributeMenuButtonWidget) return;
	AttributeMenuButtonWidget->SetIsEnabled(true);
}
#pragma endregion

#pragma region UI Messages
void UOverlayWidget::UIMessageWidgetRowReceived(const FUIMessageWidgetRow& Row) const
{
	if (!Row.MessageWidget) return;
	
	UMessageWidget* MessageWidget = CreateWidget<UMessageWidget>(GetOwningPlayer(), Row.MessageWidget);
	if (!MessageWidget) return;
	
	MessageWidget->SetMessageIconAndText(Row.MessageIcon, Row.MessageText);
	MessageWidget->SetAlignmentInViewport(FVector2D(0.5f, 0.5f));
	
	const FVector2D ViewportSize = UWidgetLayoutLibrary::GetViewportSize(this);
	MessageWidget->SetPositionInViewport(ViewportSize * 0.5f, true);
	
	MessageWidget->AddToViewport();
}
#pragma endregion
