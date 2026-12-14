// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerState.h"
#include "AuraPlayerState.generated.h"

class UAbilitySystemComponent;
class UAttributeSet;

UCLASS()
class AURARPG_API AAuraPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()
	
public:
	AAuraPlayerState();
	
#pragma region Overrides
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
#pragma endregion
	
#pragma region Ability System
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	UAttributeSet* GetAttributeSet() const { return AttributeSet; }
#pragma endregion
	
#pragma region Level
	int32 GetPlayerLevel() const { return PlayerLevel; }
#pragma endregion
	
private:
#pragma region Ability System
	UPROPERTY(VisibleAnywhere, Category = "Aura|AbilitySystem")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	
	UPROPERTY(VisibleAnywhere, Category = "Aura|AbilitySystem")
	TObjectPtr<UAttributeSet> AttributeSet;
#pragma endregion
	
#pragma region Level
	UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_PlayerLevel, Category = "Aura|AbilitySystem")
	int32 PlayerLevel = 1;
	
	UFUNCTION()
	void OnRep_PlayerLevel(int32 OldPlayerLevel);
#pragma endregion
};
