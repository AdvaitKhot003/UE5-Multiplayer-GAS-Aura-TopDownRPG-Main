// No Copyright.

#include "UI/UserWidget/Overlay/Message/MessageWidget.h"

#include "Animation/WidgetAnimation.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

#pragma region Message
void UMessageWidget::SetMessageIconAndText(UTexture2D* MessageIcon, const FText& MessageText) const
{
	if (Image_MessageIcon)
	{
		if (MessageIcon)
		{
			Image_MessageIcon->SetBrushFromTexture(MessageIcon);
			Image_MessageIcon->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
		}
		else
		{
			Image_MessageIcon->SetVisibility(ESlateVisibility::Collapsed);
		}
	}
	
	if (Text_Message && !MessageText.IsEmpty())
	{
		Text_Message->SetText(MessageText);
	}
}

void UMessageWidget::SetSubMessageText(const FText& SubMessageText) const
{
	if (!Text_SubMessage) return;
	
	if (SubMessageText.IsEmpty())
	{
		Text_SubMessage->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}
	
	Text_SubMessage->SetText(SubMessageText);
	Text_SubMessage->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
}

void UMessageWidget::SetMessageTextColor(const FLinearColor& TextColor) const
{
	const FSlateColor SlateColor(TextColor);
	if (Text_Message) Text_Message->SetColorAndOpacity(SlateColor);
	if (Text_SubMessage) Text_SubMessage->SetColorAndOpacity(SlateColor);
}
#pragma endregion

#pragma region Overrides
void UMessageWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	if (!MessageAnimation) return;
	
	FWidgetAnimationDynamicEvent FinishedEvent;
	FinishedEvent.BindDynamic(this, &ThisClass::OnMessageAnimationFinished);
	BindToAnimationFinished(MessageAnimation, FinishedEvent);
}

void UMessageWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (!MessageAnimation) return;
	PlayAnimation(MessageAnimation);
}
#pragma endregion

#pragma region Callbacks
void UMessageWidget::OnMessageAnimationFinished()
{
	if (OnMessageFinished.IsBound())
	{
		OnMessageFinished.Broadcast();
		return;
	}
	RemoveFromParent();
}
#pragma endregion
