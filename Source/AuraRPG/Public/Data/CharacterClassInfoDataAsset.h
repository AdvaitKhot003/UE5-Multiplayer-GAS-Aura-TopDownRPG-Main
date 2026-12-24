// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "CharacterClassInfoDataAsset.generated.h"

class UGameplayEffect;
class UAuraGameplayAbility;

USTRUCT(BlueprintType)
struct FCharacterClassInfo
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> PrimaryAttributes;
	
	UPROPERTY(EditDefaultsOnly)
	TArray<TSubclassOf<UAuraGameplayAbility>> StartupAbilities;
};

UCLASS()
class AURARPG_API UCharacterClassInfoDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:
#pragma region Lookup
	FCharacterClassInfo FindCharacterClassInfoByTag(const FGameplayTag& CharacterClassTag) const;
#pragma endregion
	
#pragma region Character Class Defaults
	UPROPERTY(EditDefaultsOnly, Category = "Character Class Defaults", meta = (Categories = "Character.Class"))
	TMap<FGameplayTag, FCharacterClassInfo> CharacterClassInformation;
#pragma endregion
	
#pragma region Shared Class Defaults
	UPROPERTY(EditDefaultsOnly, Category = "Shared Class Defaults")
	TSubclassOf<UGameplayEffect> SecondaryAttributes;
	
	UPROPERTY(EditDefaultsOnly, Category = "Shared Class Defaults")
	TSubclassOf<UGameplayEffect> ResistanceAttributes;
	
	UPROPERTY(EditDefaultsOnly, Category = "Shared Class Defaults")
	TSubclassOf<UGameplayEffect> VitalAttributes;
	
	UPROPERTY(EditDefaultsOnly, Category = "Shared Class Defaults")
	TArray<TSubclassOf<UAuraGameplayAbility>> SharedAbilities;
#pragma endregion
};
