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
	
	void BroadcastInitialValues() const;
	void BindCallbackToDependencies();
	
	FOnAttributeValueChangeDelegate OnAttributeValueChangeDelegate;
	
#pragma region Enemy Interface
	virtual void HighlightEnemy() override;
	virtual void UnhighlightEnemy() override;
#pragma endregion
	
#pragma region Ability System Interface
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UAttributeSet* GetAttributeSet() const override;
#pragma endregion
	
#pragma region Combat Interface
	virtual int32 GetCharacterLevel() const override;
#pragma endregion
	
	virtual void MulticastHandleDeath_Implementation() override;
	
protected:
	virtual void InitAbilityCharacterInfo() override;
	virtual void InitDefaultAttributes(UAbilitySystemComponent* SourceASC) override;
	
	virtual void Die() override;
	
private:
	UPROPERTY(EditAnywhere, Category = "Aura|AbilitySystem")
	int32 EnemyLevel = 1;
	
	void EnemyHitReactTagCountChanged(const FGameplayTag CallbackTag, int32 NewCount);
	
	UPROPERTY(VisibleAnywhere, Category = "Aura|UserWidget")
	TObjectPtr<UWidgetComponent> HealthBarWidget;
};
