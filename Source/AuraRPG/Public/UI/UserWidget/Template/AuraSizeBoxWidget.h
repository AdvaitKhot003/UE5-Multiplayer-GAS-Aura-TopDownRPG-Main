// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "UI/UserWidget/AuraUserWidget.h"
#include "AuraSizeBoxWidget.generated.h"

class USizeBox;

UCLASS()
class AURARPG_API UAuraSizeBoxWidget : public UAuraUserWidget
{
	GENERATED_BODY()
	
protected:
#pragma region Overrides
	virtual void NativePreConstruct() override;
#pragma endregion
	
private:
#pragma region SizeBox Configuration
	UPROPERTY(EditAnywhere, Category = "Aura|SizeBox")
	float SizeBoxWidth = 100.f;
	
	UPROPERTY(EditAnywhere, Category = "Aura|SizeBox")
	float SizeBoxHeight = 100.f;
#pragma endregion
	
#pragma region Bound Widgets
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USizeBox> SizeBox_Root;
#pragma endregion
};
