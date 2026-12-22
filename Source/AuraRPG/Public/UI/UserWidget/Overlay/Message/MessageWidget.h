// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "UI/UserWidget/AuraUserWidget.h"
#include "MessageWidget.generated.h"

class UImage;
class UTextBlock;
class UTexture2D;
class UWidgetAnimation;

UCLASS()
class AURARPG_API UMessageWidget : public UAuraUserWidget
{
	GENERATED_BODY()
	
public:
#pragma region Message
	void SetMessageIconAndText(UTexture2D* MessageIcon, const FText& MessageText) const;
	void SetSubMessageText(const FText& SubMessageText) const;
	void SetMessageTextColor(const FLinearColor& TextColor) const;
#pragma endregion
	
#pragma region Delegates
	FSimpleMulticastDelegate OnMessageFinished;
#pragma endregion
	
protected:
#pragma region Overrides
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;
#pragma endregion
	
private:
#pragma region Callbacks
	UFUNCTION()
	void OnMessageAnimationFinished();
#pragma endregion
	
#pragma region Bound Widgets
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UImage> Image_MessageIcon;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Message;
	
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Text_SubMessage;
#pragma endregion
	
#pragma region Bound Animations
	UPROPERTY(Transient, meta = (BindWidgetAnim))
	TObjectPtr<UWidgetAnimation> MessageAnimation;
#pragma endregion
};
