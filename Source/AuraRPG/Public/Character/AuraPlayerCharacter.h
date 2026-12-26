// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "AuraCharacterBase.h"
#include "AuraPlayerCharacter.generated.h"

class UAuraAbilitySystemComponent;
class UAuraAttributeSet;
class UCameraComponent;
class USpringArmComponent;
class UWidgetComponent;

UCLASS()
class AURARPG_API AAuraPlayerCharacter : public AAuraCharacterBase
{
	GENERATED_BODY()
	
public:
	AAuraPlayerCharacter();
	
#pragma region Overrides
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;
#pragma endregion
	
#pragma region Ability System Interface
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UAttributeSet* GetAttributeSet() const override;
#pragma endregion
	
#pragma region Combat Interface
	virtual int32 GetCharacterLevel() const override;
#pragma endregion
	
protected:
#pragma region Ability System Initialization
	virtual void InitAbilityCharacterInfo() override;
	virtual void InitDefaultAttributes(UAbilitySystemComponent* AbilitySystemComp) override;
	virtual void GrantStartupAbilities(UAbilitySystemComponent* AbilitySystemComp) override;
#pragma endregion
	
#pragma region Combat & Death
	virtual void HandleDeath() override;
#pragma endregion
	
private:
#pragma region Components
	UPROPERTY(VisibleAnywhere, Category = "Aura|Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;
	
	UPROPERTY(VisibleAnywhere, Category = "Aura|Camera")
	TObjectPtr<UCameraComponent> FollowCamera;
	
	UPROPERTY(VisibleAnywhere, Category = "Aura|UserWidget")
	TObjectPtr<UWidgetComponent> HealthBarComponent;
#pragma endregion
	
#pragma region Health Bar
	bool bHealthBarInitialized = false;
	
	bool ShouldShowHealthBar() const;
	void InitHealthBar();
	
	bool BindHealthBarAttributes(const UAuraAttributeSet* AuraAS, UAuraAbilitySystemComponent* AuraASC);
#pragma endregion
};
