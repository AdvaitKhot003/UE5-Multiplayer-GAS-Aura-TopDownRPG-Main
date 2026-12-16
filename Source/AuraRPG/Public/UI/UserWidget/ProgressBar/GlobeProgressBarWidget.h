// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "UI/UserWidget/ProgressBar/ProgressBarWidget.h"
#include "GlobeProgressBarWidget.generated.h"

class UImage;

UCLASS()
class AURARPG_API UGlobeProgressBarWidget : public UProgressBarWidget
{
	GENERATED_BODY()
	
public:
#pragma region Overrides
	virtual void WidgetControllerSet_Implementation() override;
#pragma endregion
	
protected:
#pragma region Overrides
	virtual void NativePreConstruct() override;
#pragma endregion
	
private:
#pragma region Globe Configuration
	UPROPERTY(EditAnywhere, Category = "Aura|GlobeConfiguration")
	FSlateBrush GlobeRingBrush;
	
	UPROPERTY(EditAnywhere, Category = "Aura|GlobeConfiguration")
	FSlateBrush GlobeGlassBrush;
#pragma endregion
	
#pragma region Bound Widgets
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_GlobeRing;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_GlobeGlass;
#pragma endregion
};
