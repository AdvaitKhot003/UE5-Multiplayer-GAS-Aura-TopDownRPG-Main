// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "UI/WidgetController/AuraWidgetController.h"
#include "AttributeMenuWidgetController.generated.h"

class UAuraAttributeInfoDataAsset;
struct FAuraAttributeInfo;
struct FGameplayTag;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnAttributeInfoChangeDelegate, const FAuraAttributeInfo&);

UCLASS()
class AURARPG_API UAttributeMenuWidgetController : public UAuraWidgetController
{
	GENERATED_BODY()
	
public:
#pragma region Overrides
	virtual void BroadcastInitialValues() override;
	virtual void BindCallbackToDependencies() override;
#pragma endregion
	
#pragma region Delegates
	FOnAttributeInfoChangeDelegate OnAttributeInfoChangeDelegate;
#pragma endregion
	
private:
#pragma region Attribute Data
	void BroadcastAttributeInfo(const FGameplayTag& AttributeTag, float NewValue) const;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|DataAsset")
	TObjectPtr<UAuraAttributeInfoDataAsset> AttributeInfoDataAsset;
#pragma endregion
};
