// No Copyright.

#include "UI/UserWidget/AuraUserWidget.h"

#pragma region Widget Controller
void UAuraUserWidget::SetWidgetController(UObject* InWidgetController)
{
	if (!InWidgetController) return;
	
	WidgetController = InWidgetController;
	WidgetControllerSet();
}

void UAuraUserWidget::WidgetControllerSet_Implementation()
{
	
}
#pragma endregion
