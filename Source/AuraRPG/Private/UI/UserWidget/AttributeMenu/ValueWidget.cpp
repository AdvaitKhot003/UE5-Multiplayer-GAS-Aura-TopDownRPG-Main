// No Copyright.

#include "UI/UserWidget/AttributeMenu/ValueWidget.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"

#pragma region Attribute Value
void UValueWidget::SetAttributeValue(float AttributeValue) const
{
	if (!TextBlock_Value) return;
	TextBlock_Value->SetText(FText::AsNumber(AttributeValue));
}
#pragma endregion

#pragma region Overrides
void UValueWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	
	if (!Image_Background || !Image_Frame) return;
	
	Image_Background->SetBrush(BackgroundBrush);
	Image_Frame->SetBrush(FrameBrush);
}
#pragma endregion
