// No Copyright.

#include "UI/UserWidget/ProgressBar/GlobeProgressBarWidget.h"

#include "Components/Image.h"
#include "UI/WidgetController/OverlayWidgetController.h"

#pragma region Overrides
void UGlobeProgressBarWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	
	if (!Image_GlobeRing || !Image_GlobeGlass) return;
	
	Image_GlobeRing->SetBrush(GlobeRingBrush);
	Image_GlobeGlass->SetBrush(GlobeGlassBrush);
}

void UGlobeProgressBarWidget::WidgetControllerSet_Implementation()
{
	UOverlayWidgetController* OverlayWidgetController = Cast<UOverlayWidgetController>(WidgetController);
	if (!OverlayWidgetController) return;
	
	OverlayWidgetController->OnAttributeValueChangeDelegate.AddUObject(this, &ThisClass::AttributeValueChangeReceived);
}
#pragma endregion
