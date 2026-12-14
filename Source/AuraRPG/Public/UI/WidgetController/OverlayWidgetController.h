// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "GameplayTagContainer.h"
#include "UI/WidgetController/AuraWidgetController.h"
#include "OverlayWidgetController.generated.h"

class UMessageWidget;
class UTexture2D;

USTRUCT(BlueprintType)
struct FUIMessageWidgetRow : public FTableRowBase
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|UI")
	FGameplayTag MessageTag = FGameplayTag();
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|UI")
	FText MessageText = FText();
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|UI")
	TObjectPtr<UTexture2D> MessageIcon = nullptr;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|UI")
	TSubclassOf<UMessageWidget> MessageWidget = nullptr;
};

DECLARE_MULTICAST_DELEGATE_TwoParams(FOnAttributeValueChangeDelegate, const FGameplayTag&, float);
DECLARE_MULTICAST_DELEGATE_OneParam(FUIMessageWidgetRowSignature, const FUIMessageWidgetRow&);

UCLASS()
class AURARPG_API UOverlayWidgetController : public UAuraWidgetController
{
	GENERATED_BODY()
	
public:
#pragma region Overrides
	virtual void BroadcastInitialValues() override;
	virtual void BindCallbackToDependencies() override;
#pragma endregion
	
#pragma region Delegates
	FOnAttributeValueChangeDelegate OnAttributeValueChangeDelegate;
	FUIMessageWidgetRowSignature UIMessageWidgetRowDelegate;
#pragma endregion
	
private:
#pragma region UI Messages
	void GameplayEffectAssetTagsReceived(const FGameplayTagContainer& AssetTags) const;
	
	template<typename T>
	T* FindDataTableRowByTag(const UDataTable* DataTable, const FGameplayTag& InMessageTag) const;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|DataTable")
	TObjectPtr<UDataTable> UIMessageWidgetDataTable;
#pragma endregion
};

template <typename T>
T* UOverlayWidgetController::FindDataTableRowByTag(const UDataTable* DataTable, const FGameplayTag& InMessageTag) const
{
	if (!DataTable) return nullptr;
	
	T* Row = DataTable->FindRow<T>(InMessageTag.GetTagName(), TEXT("FindDataTableRowByTag"));
	if (!Row) return nullptr;
	return Row;
}
