// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "UI/UserWidget/Template/AuraSizeBoxWidget.h"
#include "ValueWidget.generated.h"

class UImage;
class UTextBlock;

UCLASS()
class AURARPG_API UValueWidget : public UAuraSizeBoxWidget
{
	GENERATED_BODY()
	
public:
#pragma region Attribute Value
	void SetAttributeValue(float AttributeValue) const;
#pragma endregion
	
protected:
#pragma region Overrides
	virtual void NativePreConstruct() override;
#pragma endregion
	
private:
#pragma region Configuration
	UPROPERTY(EditAnywhere, Category = "Aura|Value")
	FSlateBrush BackgroundBrush;
	
	UPROPERTY(EditAnywhere, Category = "Aura|Value")
	FSlateBrush FrameBrush;
#pragma endregion
	
#pragma region Bound Widgets
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Background;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Frame;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextBlock_Value;
#pragma endregion
};
