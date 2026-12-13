// No Copyright.

#include "Data/CharacterClassInfoDataAsset.h"

#pragma region Lookup
FCharacterClassInfo UCharacterClassInfoDataAsset::FindCharacterClassInfoByTag(const FGameplayTag& CharacterClassTag) const
{
	if (!CharacterClassTag.IsValid()) return FCharacterClassInfo();
	
	if (const FCharacterClassInfo* FoundInfo = CharacterClassInformation.Find(CharacterClassTag))
	{
		return *FoundInfo;
	}
	return FCharacterClassInfo();
}
#pragma endregion
