// No Copyright.

#pragma once

#include "CoreMinimal.h"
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
	
private:
#pragma region Character Class Defaults
	UPROPERTY(EditDefaultsOnly, Category = "Aura|CharacterClassDefaults")
	TObjectPtr<UCharacterClassInfoDataAsset> EnemyClassInfo;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|CharacterClassDefaults")
	TObjectPtr<UCharacterClassInfoDataAsset> PlayerClassInfo;
#pragma endregion
};
