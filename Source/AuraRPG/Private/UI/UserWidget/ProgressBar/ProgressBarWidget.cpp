// No Copyright.

#include "UI/UserWidget/ProgressBar/ProgressBarWidget.h"

#include "Components/ProgressBar.h"

#pragma region Attribute Updates
void UProgressBarWidget::AttributeValueChangeReceived(const FGameplayTag& Tag, float Value)
{
	if (Tag.MatchesTagExact(AttributeTag)) SetPercentValue(Value);
	else if (Tag.MatchesTagExact(MaxAttributeTag)) SetPercentMaxValue(Value);
}
#pragma endregion

#pragma region Overrides
void UProgressBarWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	
	if (!ProgressBar_Main || !ProgressBar_Ghost) return;
	
	FProgressBarStyle MainBarStyle;
	MainBarStyle.SetBackgroundImage(FSlateNoResource());
	MainBarStyle.SetFillImage(MainBarFillBrush);
	MainBarStyle.SetMarqueeImage(FSlateNoResource());
	ProgressBar_Main->SetWidgetStyle(MainBarStyle);
	
	ProgressBar_Main->SetFillColorAndOpacity(bUseDynamicColor ? HighPercentColor : DefaultPercentColor);
	
	FProgressBarStyle GhostBarStyle;
	GhostBarStyle.SetBackgroundImage(FSlateNoResource());
	GhostBarStyle.SetFillImage(GhostBarFillBrush);
	GhostBarStyle.SetMarqueeImage(FSlateNoResource());
	ProgressBar_Ghost->SetWidgetStyle(GhostBarStyle);
}

void UProgressBarWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	
	if (!ProgressBar_Ghost) return;
	
	const float GhostPercentCurrent = ProgressBar_Ghost->GetPercent();
	if (FMath::IsNearlyEqual(GhostPercentCurrent, GhostPercentTarget)) return;
	
	const float GhostPercentNext = FMath::FInterpTo(
		GhostPercentCurrent, GhostPercentTarget, InDeltaTime, GhostInterpSpeed);
	
	SetProgressBarGhostPercent(GhostPercentNext);
}

void UProgressBarWidget::NativeDestruct()
{
	if (const UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(ProgressBarTimerHandle);
	}
	
	Super::NativeDestruct();
}
#pragma endregion

#pragma region Progress Bar
void UProgressBarWidget::SetPercentValue(float NewValue)
{
	PercentValue = NewValue;
	bHasPercentValue = true;
	UpdatePercent();
}

void UProgressBarWidget::SetPercentMaxValue(float NewValue)
{
	PercentMaxValue = NewValue;
	bHasPercentMaxValue = true;
	UpdatePercent();
}

void UProgressBarWidget::UpdatePercent()
{
	if (!bHasPercentValue || !bHasPercentMaxValue || PercentMaxValue <= 0.f) return;
	SetProgressBarPercent(FMath::Clamp(PercentValue / PercentMaxValue, 0.f, 1.f));
}

void UProgressBarWidget::SetProgressBarPercent(float Percent)
{
	if (!ProgressBar_Main) return;
	ProgressBar_Main->SetPercent(Percent);
	UpdateProgressBarColor(Percent);
	
	if (!bHasReceivedInitialValue)
	{
		bHasReceivedInitialValue = true;
		GhostPercentTarget = Percent;
		SetProgressBarGhostPercent(Percent);
		return;
	}
	
	const UWorld* World = GetWorld();
	if (!World) return;
	
	if (ProgressBar_Ghost && Percent >= ProgressBar_Ghost->GetPercent())
	{
		World->GetTimerManager().ClearTimer(ProgressBarTimerHandle);
		GhostPercentTarget = Percent;
		SetProgressBarGhostPercent(Percent);
		return;
	}
	
	GhostPercentTarget = ProgressBar_Ghost ? ProgressBar_Ghost->GetPercent() : Percent;
	
	FTimerDelegate TimerDelegate;
	TimerDelegate.BindUObject(this, &ThisClass::OnProgressBarPercentSet, Percent);
	
	World->GetTimerManager().SetTimer(ProgressBarTimerHandle, TimerDelegate, GhostTargetDelay, false);
}

void UProgressBarWidget::OnProgressBarPercentSet(float Percent)
{
	GhostPercentTarget = Percent;
}

void UProgressBarWidget::UpdateProgressBarColor(float Percent) const
{
	if (!bUseDynamicColor || !ProgressBar_Main) return;
	
	FLinearColor TargetColor;
	
	if (Percent >= 0.5f)
	{
		const float Alpha = FMath::GetRangePct(0.5f, 1.0f, Percent);
		TargetColor = FMath::Lerp(MidPercentColor, HighPercentColor, Alpha);
	}
	else if (Percent >= 0.1f)
	{
		const float Alpha = FMath::GetRangePct(0.1f, 0.5f, Percent);
		TargetColor = FMath::Lerp(LowPercentColor, MidPercentColor, Alpha);
	}
	else
	{
		TargetColor = LowPercentColor;
	}
	
	ProgressBar_Main->SetFillColorAndOpacity(TargetColor);
}

void UProgressBarWidget::SetProgressBarGhostPercent(float Percent) const
{
	if (!ProgressBar_Ghost) return;
	ProgressBar_Ghost->SetPercent(Percent);
}
#pragma endregion
