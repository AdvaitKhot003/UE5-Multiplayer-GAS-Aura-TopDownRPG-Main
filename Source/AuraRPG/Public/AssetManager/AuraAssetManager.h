// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "Engine/AssetManager.h"
#include "AuraAssetManager.generated.h"

UCLASS()
class AURARPG_API UAuraAssetManager : public UAssetManager
{
	GENERATED_BODY()
	
public:
#pragma region Singleton
	static UAuraAssetManager& GetAuraAssetManager();
#pragma endregion
	
#pragma region Overrides
	virtual void StartInitialLoading() override;
#pragma endregion
};
