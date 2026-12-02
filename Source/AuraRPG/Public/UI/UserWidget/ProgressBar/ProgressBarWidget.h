// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "UI/UserWidget/Template/AuraSizeBoxWidget.h"
#include "ProgressBarWidget.generated.h"

class UProgressBar;

UCLASS()
class AURARPG_API UProgressBarWidget : public UAuraSizeBoxWidget
{
	GENERATED_BODY()
	
public:
	void AttributeValueChangeReceived(const FGameplayTag& Tag, float Value);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aura|BasicProgressBar")
	FSlateBrush BasicBarFillBrush;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aura|GhostProgressBar")
	FSlateBrush GhostBarFillBrush;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aura|GhostProgressBar")
	float GhostTargetDelay = 0.5f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aura|GhostProgressBar")
	float GhostInterpSpeed = 1.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aura|BasicProgressBar")
	bool bUseDynamicColor = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aura|BasicProgressBar",
		meta = (EditCondition = "!bUseDynamicColor"))
	FLinearColor DefaultPercentColor = FLinearColor::White;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aura|BasicProgressBar",
		meta = (EditCondition = "bUseDynamicColor"))
	FLinearColor HighPercentColor = FLinearColor::Green;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aura|BasicProgressBar",
		meta = (EditCondition = "bUseDynamicColor"))
	FLinearColor MidPercentColor = FLinearColor::Yellow;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Aura|BasicProgressBar",
		meta = (EditCondition = "bUseDynamicColor"))
	FLinearColor LowPercentColor = FLinearColor::Red;
	
protected:
	virtual void NativePreConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProgressBar> ProgressBar_Basic;
	
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProgressBar> ProgressBar_Ghost;
	
	UPROPERTY(EditAnywhere, Category = "Aura|Attributes", meta = (Categories = "Attribute"))
	FGameplayTag AttributeTag;
	
	UPROPERTY(EditAnywhere, Category = "Aura|Attributes", meta = (Categories = "Attribute"))
	FGameplayTag MaxAttributeTag;
	
private:
	float PercentValue = 0.f;
	float PercentMaxValue = 0.f;
	float GhostPercentTarget = 0.f;
	
	bool bHasPercentValue = false;
	bool bHasPercentMaxValue = false;
	bool bHasReceivedInitialValue = false;
	
	FTimerHandle ProgressBarTimerHandle;
	
	void SetProgressBarPercent(float Percent);
	void OnProgressBarGlobePercentSet(float Percent);
	void UpdateProgressBarColor(float Percent) const;
	
	void SetPercentValue(float NewValue);
	void SetPercentMaxValue(float NewValue);
	void UpdatePercent();
	
	void SetProgressBarGhostPercent(float Percent) const;
};
