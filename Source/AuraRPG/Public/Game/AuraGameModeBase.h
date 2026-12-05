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
	FORCEINLINE const UCharacterClassInfoDataAsset* GetEnemyClassInfo() const { return EnemyClassInfo; }
	FORCEINLINE const UCharacterClassInfoDataAsset* GetPlayerClassInfo() const { return PlayerClassInfo; }
	
private:
	UPROPERTY(EditDefaultsOnly, Category = "Aura|CharacterClassDefaults")
	TObjectPtr<UCharacterClassInfoDataAsset> EnemyClassInfo;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|CharacterClassDefaults")
	TObjectPtr<UCharacterClassInfoDataAsset> PlayerClassInfo;
};
