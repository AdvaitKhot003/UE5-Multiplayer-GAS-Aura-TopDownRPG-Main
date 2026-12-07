// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AuraAbilitySystemLibrary.generated.h"

class UOverlayWidgetController;
class UAttributeMenuWidgetController;
class UCharacterClassInfoDataAsset;

UCLASS()
class AURARPG_API UAuraAbilitySystemLibrary : public UAbilitySystemBlueprintLibrary
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintPure, Category = "Aura|AbilitySystemLibrary|WidgetController",
		meta = (WorldContext = "WorldContextObject"))
	static UOverlayWidgetController* GetOverlayWidgetController(const UObject* WorldContextObject);
	
	UFUNCTION(BlueprintPure, Category = "Aura|AbilitySystemLibrary|WidgetController",
		meta = (WorldContext = "WorldContextObject"))
	static UAttributeMenuWidgetController* GetAttributeMenuWidgetController(const UObject* WorldContextObject);
	
	UFUNCTION(BlueprintPure, Category = "Aura|AbilitySystemLibrary|CharacterClassDefaults",
		meta = (WorldContext = "WorldContextObject"))
	static const UCharacterClassInfoDataAsset* GetPlayerClassInfo(const UObject* WorldContextObject);
	
	UFUNCTION(BlueprintPure, Category = "Aura|AbilitySystemLibrary|CharacterClassDefaults",
		meta = (WorldContext = "WorldContextObject"))
	static const UCharacterClassInfoDataAsset* GetEnemyClassInfo(const UObject* WorldContextObject);
	
	UFUNCTION(BlueprintCallable, Category = "Aura|AbilitySystemLibrary|CharacterClassDefaults")
	static void InitializeDefaultAttributes(const UCharacterClassInfoDataAsset* ClassInfo,
		const FGameplayTag& CharacterClassTag, float Level, UAbilitySystemComponent* AbilitySystemComponent);
	
	UFUNCTION(BlueprintCallable, Category = "AuraAbilitySystemLibrary|CharacterClassDefaults")
	static void GiveStartupAbilities(
		const UObject* WorldContextObject, UAbilitySystemComponent* AbilitySystemComponent, bool bIsPlayer = false);
};
