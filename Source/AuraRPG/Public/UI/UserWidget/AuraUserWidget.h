// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AuraUserWidget.generated.h"

UCLASS()
class AURARPG_API UAuraUserWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
#pragma region Widget Controller
	UFUNCTION(BlueprintCallable, Category = "Aura|UserWidget")
	void SetWidgetController(UObject* InWidgetController);
	
	UObject* GetWidgetController() const { return WidgetController; }
#pragma endregion
	
protected:
#pragma region Widget Controller
	UFUNCTION(BlueprintNativeEvent, Category = "Aura|UserWidget")
	void WidgetControllerSet();
	
	UPROPERTY(BlueprintReadOnly, Category = "Aura|UserWidget")
	TObjectPtr<UObject> WidgetController;
#pragma endregion
};
