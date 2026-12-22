// No Copyright.

#include "UI/WidgetComponent/DamageTextComponent.h"

#include "Types/AuraAbilityTypes.h"
#include "UI/UserWidget/Overlay/Message/MessageWidget.h"

#pragma region Constructor
UDamageTextComponent::UDamageTextComponent()
{
	SetWidgetSpace(EWidgetSpace::Screen);
	SetDrawAtDesiredSize(true);
	Super::SetCollisionEnabled(ECollisionEnabled::NoCollision);
}
#pragma endregion

#pragma region Damage
void UDamageTextComponent::SetDamageText(const FDamageTextData& DamageTextData)
{
	UUserWidget* UserWidget = GetUserWidgetObject();
	if (!UserWidget)
	{
		InitWidget();
		UserWidget = GetUserWidgetObject();
	}
	
	UMessageWidget* MessageWidget = Cast<UMessageWidget>(UserWidget);
	if (!MessageWidget)
	{
		DestroyComponent();
		return;
	}
	
	if (!MessageWidget->OnMessageFinished.IsBoundToObject(this))
	{
		MessageWidget->OnMessageFinished.AddUObject(this, &ThisClass::HandleMessageFinished);
	}
	
	FNumberFormattingOptions FormattingOptions;
	FormattingOptions.SetUseGrouping(false);
	FormattingOptions.SetMinimumFractionalDigits(0);
	FormattingOptions.SetMaximumFractionalDigits(2);
	
	const FText DamageTextValue = FText::AsNumber(DamageTextData.DamageMagnitude, &FormattingOptions);
	MessageWidget->SetMessageIconAndText(nullptr, DamageTextValue);
	
	const FText DamageTextMessage = GetDamageHitMessage(DamageTextData.bBlockedHit, DamageTextData.bCriticalHit);
	MessageWidget->SetSubMessageText(DamageTextMessage);
	
	const FLinearColor DamageTextColor = GetDamageTextColor(DamageTextData.bBlockedHit, DamageTextData.bCriticalHit);
	MessageWidget->SetMessageTextColor(DamageTextColor);
}
#pragma endregion

#pragma region Callbacks
void UDamageTextComponent::HandleMessageFinished()
{
	DestroyComponent();
}
#pragma endregion

#pragma region Helpers
FLinearColor UDamageTextComponent::GetDamageTextColor(bool bBlockedHit, bool bCriticalHit) const
{
	if (bBlockedHit && bCriticalHit) return BlockedCriticalDamageColor;
	if (bCriticalHit) return CriticalDamageColor;
	if (bBlockedHit) return BlockedDamageColor;
	return NormalDamageColor;
}

FText UDamageTextComponent::GetDamageHitMessage(bool bBlockedHit, bool bCriticalHit) const
{
	if (bBlockedHit && bCriticalHit) return BlockedCriticalHitMessage;
	if (bCriticalHit) return CriticalHitMessage;
	if (bBlockedHit) return BlockedHitMessage;
	return FText::GetEmpty();
}
#pragma endregion
