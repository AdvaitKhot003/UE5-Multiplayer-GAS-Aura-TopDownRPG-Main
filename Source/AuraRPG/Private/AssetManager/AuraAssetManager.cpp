// No Copyright.

#include "AssetManager/AuraAssetManager.h"

#pragma region Singleton
UAuraAssetManager& UAuraAssetManager::GetAuraAssetManager()
{
	check(GEngine);
	UAuraAssetManager* AuraAssetManager = CastChecked<UAuraAssetManager>(GEngine->AssetManager);
	return *AuraAssetManager;
}
#pragma endregion

#pragma region Overrides
void UAuraAssetManager::StartInitialLoading()
{
	Super::StartInitialLoading();
}
#pragma endregion
