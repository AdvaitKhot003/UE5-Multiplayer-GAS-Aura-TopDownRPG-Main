// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "UI/UserWidget/Template/AuraSizeBoxWidget.h"
#include "ButtonWidget.generated.h"

class UButton;
class UImage;
class UTextBlock;

DECLARE_MULTICAST_DELEGATE(FOnButtonWidgetClicked);

UCLASS()
class AURARPG_API UButtonWidget : public UAuraSizeBoxWidget
{
	GENERATED_BODY()
	
public:
#pragma region Delegates
	FOnButtonWidgetClicked OnButtonClicked;
#pragma endregion
	
protected:
#pragma region Overrides
	virtual void NativePreConstruct() override;
	virtual void NativeOnInitialized() override;
#pragma endregion
	
private:
#pragma region Callbacks
	UFUNCTION()
	void HandleButtonClicked() const;
#pragma endregion
	
#pragma region Button Configuration
	UPROPERTY(EditAnywhere, Category = "Aura|Button")
	FText ButtonText;
	
	UPROPERTY(EditAnywhere, Category = "Aura|Button")
	FSlateFontInfo FontStyle;
	
	UPROPERTY(EditAnywhere, Category = "Aura|Button")
	FSlateBrush ButtonBorderBrush;
	
	UPROPERTY(EditAnywhere, Category = "Aura|Button")
	FSlateBrush ButtonNormalBrush;
	
	UPROPERTY(EditAnywhere, Category = "Aura|Button")
	FSlateBrush ButtonHoveredBrush;
	
	UPROPERTY(EditAnywhere, Category = "Aura|Button")
	FSlateBrush ButtonPressedBrush;
	
	UPROPERTY(EditAnywhere, Category = "Aura|Button")
	FSlateBrush ButtonDisabledBrush;
#pragma endregion
	
#pragma region Bound Widgets
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_ButtonBorder;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button_Default;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextBlock_Button;
#pragma endregion
};
