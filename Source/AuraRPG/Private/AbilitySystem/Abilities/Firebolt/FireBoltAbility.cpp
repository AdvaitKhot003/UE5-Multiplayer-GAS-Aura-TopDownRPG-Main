// No Copyright.

#include "AbilitySystem/Abilities/FireAbilities/FireBoltAbility.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "AbilitySystem/AbilityTask/AbilityTask_TargetDataUnderMouse.h"
#include "Interface/CombatInterface.h"
#include "GameplayTags/AuraGameplayTags.h"

void UFireBoltAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	check(FireboltMontage);
	
	bEventReceived = false;
	bHasTargetData = false;
	ProjectileTargetLocation = FVector::ZeroVector;
	
	UAbilityTask_TargetDataUnderMouse* TargetDataUnderMouseTask =
		UAbilityTask_TargetDataUnderMouse::CreateTargetDataUnderMouse(this);
	
	TargetDataUnderMouseTask->ValidData.AddDynamic(this, &UFireBoltAbility::OnTargetDataReceived);
	TargetDataUnderMouseTask->ReadyForActivation();
	
	UAbilityTask_WaitGameplayEvent* FireBoltEventTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, AuraGameplayTags::Event_Ability_FireBolt, nullptr, true);
	
	FireBoltEventTask->EventReceived.AddDynamic(this, &UFireBoltAbility::OnFireBoltEventReceived);
	FireBoltEventTask->ReadyForActivation();
	
	UAbilityTask_PlayMontageAndWait* FireboltMontageTask =
		UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, FireboltMontage);
	
	FireboltMontageTask->OnBlendOut.AddDynamic(this, &UFireBoltAbility::OnFireBoltMontageTaskFinished);
	FireboltMontageTask->OnCompleted.AddDynamic(this, &UFireBoltAbility::OnFireBoltMontageTaskFinished);
	FireboltMontageTask->OnInterrupted.AddDynamic(this, &UFireBoltAbility::OnFireBoltMontageTaskCancelled);
	FireboltMontageTask->OnCancelled.AddDynamic(this, &UFireBoltAbility::OnFireBoltMontageTaskCancelled);
	FireboltMontageTask->ReadyForActivation();
}

void UFireBoltAbility::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	if (ICombatInterface* CombatInterface = Cast<ICombatInterface>(GetAvatarActorFromActorInfo()))
	{
		CombatInterface->ClearMotionWarpTarget();
	}
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UFireBoltAbility::OnFireBoltMontageTaskFinished()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UFireBoltAbility::OnFireBoltMontageTaskCancelled()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}

void UFireBoltAbility::TrySpawnProjectile()
{
	if (!bEventReceived || !bHasTargetData) return;
	
	bEventReceived = false;
	bHasTargetData = false;
	
	SpawnProjectile(ProjectileTargetLocation);
}

void UFireBoltAbility::OnFireBoltEventReceived(FGameplayEventData Payload)
{
	bEventReceived = true;
	TrySpawnProjectile();
}

void UFireBoltAbility::OnTargetDataReceived(const FGameplayAbilityTargetDataHandle& TargetData)
{
	const FGameplayAbilityTargetData* Data = TargetData.Get(0);
	const FHitResult* HitResult = Data ? Data->GetHitResult() : nullptr;
	if (!HitResult || !HitResult->IsValidBlockingHit()) return;
	
	ProjectileTargetLocation = HitResult->ImpactPoint;
	
	if (ICombatInterface* CombatInterface = Cast<ICombatInterface>(GetAvatarActorFromActorInfo()))
	{
		CombatInterface->SetMotionWarpTarget(ProjectileTargetLocation);
	}
	
	bHasTargetData = true;
	TrySpawnProjectile();
}
