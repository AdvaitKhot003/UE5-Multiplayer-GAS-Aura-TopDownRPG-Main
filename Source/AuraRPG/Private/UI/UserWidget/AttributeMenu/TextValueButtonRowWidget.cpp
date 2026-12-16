// No Copyright.

#include "UI/UserWidget/AttributeMenu/TextValueButtonRowWidget.h"

#include "UI/UserWidget/Button/ButtonWidget.h"

#pragma region Overrides
void UTextValueButtonRowWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	if (!AddButtonWidget) return;
	AddButtonWidget->OnButtonClicked.AddUObject(this, &ThisClass::OnAddButtonClicked);
}
#pragma endregion

#pragma region Callbacks
void UTextValueButtonRowWidget::OnAddButtonClicked()
{
	
}
#pragma endregion
