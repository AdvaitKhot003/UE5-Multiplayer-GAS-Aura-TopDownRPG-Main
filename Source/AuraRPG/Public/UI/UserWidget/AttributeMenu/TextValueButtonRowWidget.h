// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "UI/UserWidget/AttributeMenu/TextValueRowWidget.h"
#include "TextValueButtonRowWidget.generated.h"

class UButtonWidget;

UCLASS()
class AURARPG_API UTextValueButtonRowWidget : public UTextValueRowWidget
{
	GENERATED_BODY()
	
protected:
#pragma region Overrides
	virtual void NativeOnInitialized() override;
#pragma endregion
	
private:
#pragma region Callbacks
	void OnAddButtonClicked();
#pragma endregion
	
#pragma region Bound Widgets
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButtonWidget> AddButtonWidget;
#pragma endregion
};
