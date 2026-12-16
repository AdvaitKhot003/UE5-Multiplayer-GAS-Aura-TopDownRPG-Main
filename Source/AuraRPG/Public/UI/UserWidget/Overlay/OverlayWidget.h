// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "UI/UserWidget/AuraUserWidget.h"
#include "OverlayWidget.generated.h"

class UAttributeMenuWidget;
class UButtonWidget;
class UGlobeProgressBarWidget;
class UOverlayWidgetController;
struct FUIMessageWidgetRow;

UCLASS()
class AURARPG_API UOverlayWidget : public UAuraUserWidget
{
	GENERATED_BODY()
	
public:
#pragma region Overrides
	virtual void WidgetControllerSet_Implementation() override;
#pragma endregion
	
protected:
#pragma region Overrides
	virtual void NativeOnInitialized() override;
#pragma endregion
	
private:
#pragma region Attribute Menu
	void OnAttributeMenuButtonClicked();
	void OnAttributeMenuClosed() const;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Overlay")
	TSubclassOf<UAttributeMenuWidget> AttributeMenuWidgetClass;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Overlay")
	FMargin AttributeMenuPadding = FMargin(20.f);
	
	UPROPERTY(Transient)
	TObjectPtr<UAttributeMenuWidget> AttributeMenuWidget;
#pragma endregion
	
#pragma region UI Messages
	void UIMessageWidgetRowReceived(const FUIMessageWidgetRow& Row) const;
#pragma endregion
	
#pragma region Widget Controller
	UPROPERTY(Transient)
	TObjectPtr<UOverlayWidgetController> OverlayWidgetController;
#pragma endregion
	
#pragma region Bound Widgets
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UGlobeProgressBarWidget> HealthGlobeWidget;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UGlobeProgressBarWidget> ManaGlobeWidget;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButtonWidget> AttributeMenuButtonWidget;
#pragma endregion
};
