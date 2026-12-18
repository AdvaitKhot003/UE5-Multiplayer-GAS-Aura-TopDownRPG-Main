// No Copyright.

#include "UI/WidgetComponent/DamageTextComponent.h"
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
void UDamageTextComponent::SetDamageText(float DamageValue)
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
	
	const int32 RoundedDamage = FMath::RoundToInt(DamageValue);
	FNumberFormattingOptions FormattingOptions;
	FormattingOptions.SetUseGrouping(false);
	
	const FText DamageText = FText::AsNumber(RoundedDamage, &FormattingOptions);
	MessageWidget->SetMessageIconAndText(nullptr, DamageText);
}
#pragma endregion

#pragma region Callbacks
void UDamageTextComponent::HandleMessageFinished()
{
	DestroyComponent();
}
#pragma endregion
