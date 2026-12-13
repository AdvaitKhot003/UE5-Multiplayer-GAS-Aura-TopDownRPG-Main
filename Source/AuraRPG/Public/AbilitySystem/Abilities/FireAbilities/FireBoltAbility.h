// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/ProjectileSpellAbility.h"
#include "FireBoltAbility.generated.h"

UCLASS()
class AURARPG_API UFireBoltAbility : public UProjectileSpellAbility
{
	GENERATED_BODY()
	
public:
	UFireBoltAbility();
	
protected:
#pragma region Overrides
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
#pragma endregion
	
private:
#pragma region FireBolt
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Montage")
	TObjectPtr<UAnimMontage> FireboltMontage;
	
	bool bHasTargetData = false;
	bool bEventReceived = false;
	FVector ProjectileTargetLocation = FVector::ZeroVector;
	
	void TrySpawnProjectile();
#pragma endregion
	
#pragma region Task Callbacks
	UFUNCTION()
	void OnFireBoltMontageTaskFinished();
	
	UFUNCTION()
	void OnFireBoltMontageTaskCancelled();
	
	UFUNCTION()
	void OnFireBoltEventReceived(FGameplayEventData Payload);
	
	UFUNCTION()
	void OnTargetDataReceived(const FGameplayAbilityTargetDataHandle& TargetData);
#pragma endregion
};
