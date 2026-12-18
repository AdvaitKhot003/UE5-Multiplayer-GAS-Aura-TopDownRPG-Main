// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "AuraCharacterBase.h"
#include "GameplayTagContainer.h"
#include "Interface/EnemyInterface.h"
#include "AuraEnemyCharacter.generated.h"

class UWidgetComponent;

DECLARE_MULTICAST_DELEGATE_TwoParams(FOnAttributeValueChangeDelegate, const FGameplayTag&, float);

UCLASS()
class AURARPG_API AAuraEnemyCharacter : public AAuraCharacterBase, public IEnemyInterface
{
	GENERATED_BODY()
	
public:
	AAuraEnemyCharacter();
	
	virtual void BeginPlay() override;
	
#pragma region Enemy Interface
	virtual void HighlightEnemy() override;
	virtual void UnhighlightEnemy() override;
#pragma endregion
	
#pragma region Combat Interface
	virtual int32 GetCharacterLevel() const override;
#pragma endregion
	
#pragma region Attribute Callbacks
	void BroadcastInitialValues() const;
	void BindCallbackToDependencies();
#pragma endregion
	
#pragma region Delegates
	FOnAttributeValueChangeDelegate OnAttributeValueChangeDelegate;
#pragma endregion
	
#pragma region Combat & Death
	virtual void MulticastHandleDeath_Implementation() override;
#pragma endregion
	
protected:
#pragma region Ability System Initialization
	virtual void InitAbilityCharacterInfo() override;
	virtual void InitDefaultAttributes(UAbilitySystemComponent* AbilitySystemComp) override;
	virtual void GrantStartupAbilities(UAbilitySystemComponent* AbilitySystemComp) override;
#pragma endregion
	
#pragma region Combat & Death
	virtual void Die() override;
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
};
