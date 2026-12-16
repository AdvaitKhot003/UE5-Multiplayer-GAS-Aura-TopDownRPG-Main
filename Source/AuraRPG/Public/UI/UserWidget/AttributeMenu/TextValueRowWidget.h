// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "UI/UserWidget/Template/AuraSizeBoxWidget.h"
#include "TextValueRowWidget.generated.h"

class UAttributeMenuWidgetController;
class UTextBlock;
class UValueWidget;
struct FAuraAttributeInfo;

UCLASS()
class AURARPG_API UTextValueRowWidget : public UAuraSizeBoxWidget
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
	
#pragma region Configuration
	UPROPERTY(EditAnywhere, Category = "Aura|TextValueRow", meta = (Categories = "Attribute"))
	FGameplayTag AttributeTag;
#pragma endregion
	
#pragma region Widget Controller
	UPROPERTY(Transient)
	TObjectPtr<UAttributeMenuWidgetController> AttributeMenuWidgetController;
#pragma endregion
	
private:
#pragma region Attribute Info
	void AttributeInfoChangeReceived(const FAuraAttributeInfo& AttributeInfo) const;
	void SetAttributeNameAndValue(const FText& AttributeName, float AttributeValue) const;
#pragma endregion
	
#pragma region Bound Widgets
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextBlock_Attribute;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UValueWidget> ValueWidget;
#pragma endregion
};
