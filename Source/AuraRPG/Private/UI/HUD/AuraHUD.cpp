// No Copyright.

#include "UI/HUD/AuraHUD.h"

#include "UI/UserWidget/Overlay/OverlayWidget.h"
#include "UI/WidgetController/AttributeMenuWidgetController.h"
#include "UI/WidgetController/OverlayWidgetController.h"

#pragma region Overlay
void AAuraHUD::InitOverlay(APlayerController* PC, APlayerState* PS, UAbilitySystemComponent* ASC, UAttributeSet* AS)
{
	if (!PC || !PS || !ASC || !AS) return;
	if (!PC->IsLocalPlayerController() || OverlayWidget) return;
	if (!OverlayWidgetClass) return;
	
	OverlayWidget = CreateWidget<UOverlayWidget>(PC, OverlayWidgetClass);
	if (!OverlayWidget) return;
	
	const FWidgetControllerParams Params(PC, PS, ASC, AS);
	UOverlayWidgetController* WidgetController = GetOverlayWidgetController(Params);
	if (!WidgetController) return;
	
	OverlayWidget->SetWidgetController(WidgetController);
	WidgetController->BroadcastInitialValues();
	
	OverlayWidget->AddToViewport();
}

UOverlayWidgetController* AAuraHUD::GetOverlayWidgetController(const FWidgetControllerParams& Params)
{
	if (!OverlayWidgetController)
	{
		if (!OverlayWidgetControllerClass) return nullptr;
		
		OverlayWidgetController = NewObject<UOverlayWidgetController>(this, OverlayWidgetControllerClass);
		OverlayWidgetController->SetWidgetControllerParams(Params);
		OverlayWidgetController->BindCallbackToDependencies();
	}
	return OverlayWidgetController;
}
#pragma endregion

#pragma region Attribute Menu
UAttributeMenuWidgetController* AAuraHUD::GetAttributeMenuWidgetController(const FWidgetControllerParams& Params)
{
	if (!AttributeMenuWidgetController)
	{
		if (!AttributeMenuWidgetControllerClass) return nullptr;
		
		AttributeMenuWidgetController = NewObject<UAttributeMenuWidgetController>(this, AttributeMenuWidgetControllerClass);
		AttributeMenuWidgetController->SetWidgetControllerParams(Params);
		AttributeMenuWidgetController->BindCallbackToDependencies();
	}
	return AttributeMenuWidgetController;
}
#pragma endregion
