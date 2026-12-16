// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "UI/UserWidget/Template/AuraSizeBoxWidget.h"
#include "AttributeMenuWidget.generated.h"

class UAttributeMenuWidgetController;
class UButtonWidget;
class UImage;

DECLARE_MULTICAST_DELEGATE(FOnAttributeMenuClosed);

UCLASS()
class AURARPG_API UAttributeMenuWidget : public UAuraSizeBoxWidget
{
	GENERATED_BODY()
	
public:
#pragma region Overrides
	virtual void WidgetControllerSet_Implementation() override;
#pragma endregion
	
#pragma region Delegates
	FOnAttributeMenuClosed OnAttributeMenuClosed;
#pragma endregion
	
protected:
#pragma region Overrides
	virtual void NativePreConstruct() override;
	virtual void NativeOnInitialized() override;
	virtual void NativeDestruct() override;
#pragma endregion
	
private:
#pragma region Callbacks
	void OnCloseButtonClicked();
#pragma endregion
	
#pragma region Configuration
	UPROPERTY(EditAnywhere, Category = "Aura|AttributeMenu")
	FSlateBrush BackgroundBrush;
	
	UPROPERTY(EditAnywhere, Category = "Aura|AttributeMenu")
	FSlateBrush BorderBrush;
#pragma endregion
	
#pragma region Widget Controller
	UPROPERTY(Transient)
	TObjectPtr<UAttributeMenuWidgetController> AttributeMenuWidgetController;
#pragma endregion
	
#pragma region Bound Widgets
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Background;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Border;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButtonWidget> CloseButtonWidget;
#pragma endregion
};
