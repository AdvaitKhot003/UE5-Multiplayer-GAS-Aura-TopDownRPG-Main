// No Copyright.

#include "AbilitySystem/Abilities/FireAbilities/FireBoltAbility.h"

#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"

#include "AbilitySystem/AbilityTask/AbilityTask_TargetDataUnderMouse.h"
#include "GameplayTags/AuraGameplayTags.h"
#include "Interface/CombatInterface.h"

UFireBoltAbility::UFireBoltAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	bRetriggerInstancedAbility = false;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
	
	FGameplayTagContainer AssetTags;
	AssetTags.AddTag(AuraGameplayTags::Ability_FireBolt);
	SetAssetTags(AssetTags);
}

#pragma region Overrides
void UFireBoltAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	if (!FireboltMontage)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	
	bEventReceived = false;
	bHasTargetData = false;
	ProjectileTargetLocation = FVector::ZeroVector;
	
	if (UAbilityTask_TargetDataUnderMouse* TargetDataUnderMouseTask =
		UAbilityTask_TargetDataUnderMouse::CreateTargetDataUnderMouse(this))
	{
		TargetDataUnderMouseTask->ValidData.AddDynamic(this, &ThisClass::OnTargetDataReceived);
		TargetDataUnderMouseTask->ReadyForActivation();
	}
	
	if (UAbilityTask_WaitGameplayEvent* FireBoltEventTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, AuraGameplayTags::Event_Ability_FireBolt, nullptr, true))
	{
		FireBoltEventTask->EventReceived.AddDynamic(this, &ThisClass::OnFireBoltEventReceived);
		FireBoltEventTask->ReadyForActivation();
	}
	
	if (UAbilityTask_PlayMontageAndWait* FireboltMontageTask =
		UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, FireboltMontage))
	{
		FireboltMontageTask->OnBlendOut.AddDynamic(this, &ThisClass::OnFireBoltMontageTaskFinished);
		FireboltMontageTask->OnCompleted.AddDynamic(this, &ThisClass::OnFireBoltMontageTaskFinished);
		FireboltMontageTask->OnInterrupted.AddDynamic(this, &ThisClass::OnFireBoltMontageTaskCancelled);
		FireboltMontageTask->OnCancelled.AddDynamic(this, &ThisClass::OnFireBoltMontageTaskCancelled);
		FireboltMontageTask->ReadyForActivation();
	}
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
#pragma endregion

#pragma region FireBolt
void UFireBoltAbility::TrySpawnProjectile()
{
	if (!bEventReceived || !bHasTargetData) return;
	
	bEventReceived = false;
	bHasTargetData = false;
	
	SpawnProjectile(ProjectileTargetLocation);
}
#pragma endregion

#pragma region Task Callbacks
void UFireBoltAbility::OnFireBoltMontageTaskFinished()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UFireBoltAbility::OnFireBoltMontageTaskCancelled()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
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
#pragma endregion
