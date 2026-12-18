// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "AuraWidgetComponent.h"
#include "DamageTextComponent.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class AURARPG_API UDamageTextComponent : public UAuraWidgetComponent
{
	GENERATED_BODY()
	
public:
#pragma region Constructor
	UDamageTextComponent();
#pragma endregion
	
#pragma region Damage
	void SetDamageText(float DamageValue);
#pragma endregion
	
private:
#pragma region Callbacks
	UFUNCTION()
	void HandleMessageFinished();
#pragma endregion
};
