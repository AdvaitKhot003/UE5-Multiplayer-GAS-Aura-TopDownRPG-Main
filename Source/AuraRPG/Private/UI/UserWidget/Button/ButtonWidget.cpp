// No Copyright.

#include "UI/UserWidget/Button/ButtonWidget.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

#pragma region Overrides
void UButtonWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	
	if (!Image_ButtonBorder || !Button_Default || !TextBlock_Button) return;
	
	Image_ButtonBorder->SetBrush(ButtonBorderBrush);
	
	TextBlock_Button->SetText(ButtonText);
	TextBlock_Button->SetFont(FontStyle);
	
	FButtonStyle ButtonStyle = Button_Default->GetStyle();
	ButtonStyle.SetNormal(ButtonNormalBrush);
	ButtonStyle.SetHovered(ButtonHoveredBrush);
	ButtonStyle.SetPressed(ButtonPressedBrush);
	ButtonStyle.SetDisabled(ButtonDisabledBrush);
	Button_Default->SetStyle(ButtonStyle);
}

void UButtonWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	if (!Button_Default) return;
	Button_Default->OnClicked.AddDynamic(this, &ThisClass::HandleButtonClicked);
}
#pragma endregion

#pragma region Callbacks
void UButtonWidget::HandleButtonClicked() const
{
	OnButtonClicked.Broadcast();
}
#pragma endregion
