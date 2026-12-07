// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "AuraGameplayAbility.h"
#include "HitReactAbility.generated.h"

UCLASS()
class AURARPG_API UHitReactAbility : public UAuraGameplayAbility
{
	GENERATED_BODY()
	
public:
	UHitReactAbility();
	
protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	
private:
	UPROPERTY(EditDefaultsOnly, Category = "Aura|HitReact")
	TSubclassOf<UGameplayEffect> HitReactEffectClass;
	
	FActiveGameplayEffectHandle ActiveHitReactEffectHandle;
	
	UFUNCTION()
	void OnHitReactMontageTaskFinished();
	
	UFUNCTION()
	void OnHitReactMontageTaskCancelled();
};
