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
#pragma region Attribute Updates
	void AttributeValueChangeReceived(const FGameplayTag& Tag, float Value);
#pragma endregion
	
protected:
#pragma region Overrides
	virtual void NativePreConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	virtual void NativeDestruct() override;
#pragma endregion
	
private:
#pragma region Progress Bar
	void SetPercentValue(float NewValue);
	void SetPercentMaxValue(float NewValue);
	void UpdatePercent();
	
	void SetProgressBarPercent(float Percent);
	void OnProgressBarPercentSet(float Percent);
	void UpdateProgressBarColor(float Percent) const;
	void SetProgressBarGhostPercent(float Percent) const;
	
	float PercentValue = 0.f;
	float PercentMaxValue = 0.f;
	float GhostPercentTarget = 0.f;
	
	bool bHasPercentValue = false;
	bool bHasPercentMaxValue = false;
	bool bHasReceivedInitialValue = false;
	
	FTimerHandle ProgressBarTimerHandle;
#pragma endregion
	
#pragma region Attribute Configuration
	UPROPERTY(EditAnywhere, Category = "Aura|Attributes", meta = (Categories = "Attribute"))
	FGameplayTag AttributeTag;
	
	UPROPERTY(EditAnywhere, Category = "Aura|Attributes", meta = (Categories = "Attribute"))
	FGameplayTag MaxAttributeTag;
#pragma endregion
	
#pragma region Main Progress Bar Configuration
	UPROPERTY(EditAnywhere, Category = "Aura|MainProgressBar")
	FSlateBrush MainBarFillBrush;
	
	UPROPERTY(EditAnywhere, Category = "Aura|MainProgressBar")
	bool bUseDynamicColor = false;
	
	UPROPERTY(EditAnywhere, Category = "Aura|MainProgressBar",
		meta = (EditCondition = "!bUseDynamicColor"))
	FLinearColor DefaultPercentColor = FLinearColor::White;
	
	UPROPERTY(EditAnywhere, Category = "Aura|MainProgressBar",
		meta = (EditCondition = "bUseDynamicColor"))
	FLinearColor HighPercentColor = FLinearColor::Green;
	
	UPROPERTY(EditAnywhere, Category = "Aura|MainProgressBar",
		meta = (EditCondition = "bUseDynamicColor"))
	FLinearColor MidPercentColor = FLinearColor::Yellow;
	
	UPROPERTY(EditAnywhere, Category = "Aura|MainProgressBar",
		meta = (EditCondition = "bUseDynamicColor"))
	FLinearColor LowPercentColor = FLinearColor::Red;
#pragma endregion
	
#pragma region Ghost Progress Bar Configuration
	UPROPERTY(EditAnywhere, Category = "Aura|GhostProgressBar")
	FSlateBrush GhostBarFillBrush;
	
	UPROPERTY(EditAnywhere, Category = "Aura|GhostProgressBar")
	float GhostTargetDelay = 0.5f;
	
	UPROPERTY(EditAnywhere, Category = "Aura|GhostProgressBar")
	float GhostInterpSpeed = 1.f;
#pragma endregion
	
#pragma region Bound Widgets
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> ProgressBar_Main;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> ProgressBar_Ghost;
#pragma endregion
};
