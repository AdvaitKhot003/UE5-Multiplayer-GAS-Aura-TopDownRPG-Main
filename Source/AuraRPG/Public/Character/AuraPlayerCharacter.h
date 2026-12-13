// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "AuraCharacterBase.h"
#include "AuraPlayerCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;

UCLASS()
class AURARPG_API AAuraPlayerCharacter : public AAuraCharacterBase
{
	GENERATED_BODY()
	
public:
	AAuraPlayerCharacter();
	
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;
	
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
	
private:
#pragma region Components
	UPROPERTY(VisibleAnywhere, Category = "Aura|Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;
	
	UPROPERTY(VisibleAnywhere, Category = "Aura|Camera")
	TObjectPtr<UCameraComponent> FollowCamera;
#pragma endregion
};
