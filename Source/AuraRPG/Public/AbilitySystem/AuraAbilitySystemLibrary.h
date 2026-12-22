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
#pragma region Widget Controllers
	UFUNCTION(BlueprintPure, Category = "Aura|AbilitySystemLibrary|WidgetController",
		meta = (WorldContext = "WorldContextObject"))
	static UOverlayWidgetController* GetOverlayWidgetController(const UObject* WorldContextObject);
	
	UFUNCTION(BlueprintPure, Category = "Aura|AbilitySystemLibrary|WidgetController",
		meta = (WorldContext = "WorldContextObject"))
	static UAttributeMenuWidgetController* GetAttributeMenuWidgetController(const UObject* WorldContextObject);
#pragma endregion
	
#pragma region Character Class Defaults
	UFUNCTION(BlueprintPure, Category = "Aura|AbilitySystemLibrary|CharacterClassDefaults",
		meta = (WorldContext = "WorldContextObject"))
	static const UCharacterClassInfoDataAsset* GetPlayerClassInfo(const UObject* WorldContextObject);
	
	UFUNCTION(BlueprintPure, Category = "Aura|AbilitySystemLibrary|CharacterClassDefaults",
		meta = (WorldContext = "WorldContextObject"))
	static const UCharacterClassInfoDataAsset* GetEnemyClassInfo(const UObject* WorldContextObject);
	
	UFUNCTION(BlueprintCallable, Category = "Aura|AbilitySystemLibrary|CharacterClassDefaults")
	static void InitializeDefaultAttributes(const UCharacterClassInfoDataAsset* ClassInfoDataAsset,
		const FGameplayTag& CharacterClassTag, float Level, UAbilitySystemComponent* AbilitySystemComponent);
	
	UFUNCTION(BlueprintCallable, Category = "Aura|AbilitySystemLibrary|CharacterClassDefaults")
	static void GiveStartupAbilities(const UCharacterClassInfoDataAsset* ClassInfoDataAsset,
		const FGameplayTag& CharacterClassTag, int32 Level, UAbilitySystemComponent* AbilitySystemComponent);
#pragma endregion
	
#pragma region Combat Defaults
	UFUNCTION(BlueprintPure, Category = "Aura|AbilitySystemLibrary|CombatDefaults",
		meta = (WorldContext = "WorldContextObject"))
	static float GetArmorPenetrationCoefficient(const UObject* WorldContextObject, float Level);
	
	UFUNCTION(BlueprintPure, Category = "Aura|AbilitySystemLibrary|CombatDefaults",
		meta = (WorldContext = "WorldContextObject"))
	static float GetEffectiveArmorCoefficient(const UObject* WorldContextObject, float Level);
	
	UFUNCTION(BlueprintPure, Category = "Aura|AbilitySystemLibrary|CombatDefaults",
		meta = (WorldContext = "WorldContextObject"))
	static float GetCriticalHitResistanceCoefficient(const UObject* WorldContextObject, float Level);
#pragma endregion
	
#pragma region Custom Gameplay Effect Context
	UFUNCTION(BlueprintPure, Category = "Aura|AbilitySystemLibrary|GameplayEffects")
	static bool GetIsBlockedHit(const FGameplayEffectContextHandle& EffectContextHandle);
	
	UFUNCTION(BlueprintPure, Category = "Aura|AbilitySystemLibrary|GameplayEffects")
	static bool GetIsCriticalHit(const FGameplayEffectContextHandle& EffectContextHandle);
	
	UFUNCTION(BlueprintCallable, Category = "Aura|AbilitySystemLibrary|GameplayEffects")
	static void SetIsBlockedHit(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, bool bInIsBlockedHit);
	
	UFUNCTION(BlueprintCallable, Category = "Aura|AbilitySystemLibrary|GameplayEffects")
	static void SetIsCriticalHit(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, bool bInIsCriticalHit);
#pragma endregion
};
