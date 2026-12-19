// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "ScalableFloat.h"
#include "GameFramework/GameModeBase.h"
#include "AuraGameModeBase.generated.h"

class UCharacterClassInfoDataAsset;

UCLASS()
class AURARPG_API AAuraGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
#pragma region Character Class Defaults
	const UCharacterClassInfoDataAsset* GetEnemyClassInfo() const { return EnemyClassInfo; }
	const UCharacterClassInfoDataAsset* GetPlayerClassInfo() const { return PlayerClassInfo; }
#pragma endregion
	
#pragma region Combat Defaults
	const FScalableFloat& GetArmorPenetrationCoefficient() const { return ArmorPenetrationCoefficient; }
	const FScalableFloat& GetEffectiveArmorCoefficient() const { return EffectiveArmorCoefficient; }
	const FScalableFloat& GetCriticalHitResistanceCoefficient() const { return CriticalHitResistanceCoefficient; }
#pragma endregion
	
private:
#pragma region Character Class Defaults
	UPROPERTY(EditDefaultsOnly, Category = "Aura|CharacterClassDefaults")
	TObjectPtr<UCharacterClassInfoDataAsset> EnemyClassInfo;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|CharacterClassDefaults")
	TObjectPtr<UCharacterClassInfoDataAsset> PlayerClassInfo;
#pragma endregion
	
#pragma region Combat Defaults
	UPROPERTY(EditDefaultsOnly, Category = "Aura|CombatDefaults")
	FScalableFloat ArmorPenetrationCoefficient = 1.f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|CombatDefaults")
	FScalableFloat EffectiveArmorCoefficient = 1.f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|CombatDefaults")
	FScalableFloat CriticalHitResistanceCoefficient = 1.f;
#pragma endregion
};
