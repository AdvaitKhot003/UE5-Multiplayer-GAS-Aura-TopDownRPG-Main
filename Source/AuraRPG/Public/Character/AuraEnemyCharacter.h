// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "AuraCharacterBase.h"
#include "GameplayTagContainer.h"
#include "Interface/EnemyInterface.h"
#include "AuraEnemyCharacter.generated.h"

class UAuraAbilitySystemComponent;
class UAuraAttributeSet;
class UWidgetComponent;

UCLASS()
class AURARPG_API AAuraEnemyCharacter : public AAuraCharacterBase, public IEnemyInterface
{
	GENERATED_BODY()
	
public:
	AAuraEnemyCharacter();
	
#pragma region Overrides
	virtual void BeginPlay() override;
#pragma endregion
	
#pragma region Enemy Interface
	virtual void HighlightEnemy() override;
	virtual void UnhighlightEnemy() override;
#pragma endregion
	
#pragma region Combat Interface
	virtual int32 GetCharacterLevel() const override;
#pragma endregion
	
#pragma region Attribute Callbacks
	void BindCallbackToDependencies();
#pragma endregion
	
protected:
#pragma region Ability System Initialization
	virtual void InitAbilityCharacterInfo() override;
	virtual void InitDefaultAttributes(UAbilitySystemComponent* AbilitySystemComp) override;
	virtual void GrantStartupAbilities(UAbilitySystemComponent* AbilitySystemComp) override;
#pragma endregion
	
#pragma region Combat & Death
	virtual void Die() override;
	virtual void HandleDeath() override;
#pragma endregion
	
private:
#pragma region Components
	UPROPERTY(VisibleAnywhere, Category = "Aura|UserWidget")
	TObjectPtr<UWidgetComponent> HealthBarComponent;
#pragma endregion
	
#pragma region Class Defaults
	UPROPERTY(EditAnywhere, Category = "Aura|AbilitySystem")
	int32 EnemyLevel = 1;
#pragma endregion
	
#pragma region GameplayEffect Callbacks
	void EnemyHitReactTagCountChanged(const FGameplayTag CallbackTag, int32 NewCount);
#pragma endregion
	
#pragma region Health Bar
	UPROPERTY(EditDefaultsOnly, Category = "Aura|UserWidget", meta = (ClampMin = "0.1"))
	float VisibilityDuration = 3.0f;
	
	FTimerHandle HealthBarHideTimerHandle;
	float LastKnownHealth = 0.f;
	
	void InitHealthBar();
	bool BindHealthBarAttributes(const UAuraAttributeSet* AuraAS, UAuraAbilitySystemComponent* AuraASC);
	void HandleHealthChanged(float NewHealth);
	
	void ShowHealthBar();
	void HideHealthBar();
#pragma endregion
};
