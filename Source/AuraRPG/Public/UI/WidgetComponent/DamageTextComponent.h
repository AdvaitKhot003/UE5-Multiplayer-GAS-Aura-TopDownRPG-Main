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
	void SetDamageText(const struct FDamageTextData& DamageTextData);
#pragma endregion
	
protected:
#pragma region Damage Text Colors
	UPROPERTY(EditDefaultsOnly, Category = "Aura|DamageText|Colors")
	FLinearColor NormalDamageColor = FLinearColor::White;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|DamageText|Colors")
	FLinearColor BlockedDamageColor = FLinearColor::Green;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|DamageText|Colors")
	FLinearColor CriticalDamageColor = FLinearColor::Red;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|DamageText|Colors")
	FLinearColor BlockedCriticalDamageColor = FLinearColor::Yellow;
#pragma endregion
	
#pragma region Damage Text Messages
	UPROPERTY(EditDefaultsOnly, Category = "Aura|DamageText|Messages")
	FText BlockedHitMessage = NSLOCTEXT("DamageText", "BlockedHit", "Blocked Hit!");
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|DamageText|Messages")
	FText CriticalHitMessage = NSLOCTEXT("DamageText", "CriticalHit", "Critical Hit!");
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|DamageText|Messages")
	FText BlockedCriticalHitMessage = NSLOCTEXT("DamageText", "BlockedCriticalHit", "Blocked Crit!");
#pragma endregion
	
private:
#pragma region Callbacks
	UFUNCTION()
	void HandleMessageFinished();
#pragma endregion
	
#pragma region Helpers
	FLinearColor GetDamageTextColor(bool bBlockedHit, bool bCriticalHit) const;
	FText GetDamageHitMessage(bool bBlockedHit, bool bCriticalHit) const;
#pragma endregion
};
