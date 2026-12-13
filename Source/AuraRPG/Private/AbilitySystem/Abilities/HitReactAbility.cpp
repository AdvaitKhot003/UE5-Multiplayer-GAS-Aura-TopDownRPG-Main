// No Copyright.

#include "AbilitySystem/Abilities/HitReactAbility.h"

#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "AbilitySystemComponent.h"

#include "GameplayTags/AuraGameplayTags.h"
#include "Interface/CombatInterface.h"

UHitReactAbility::UHitReactAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	bRetriggerInstancedAbility = true;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerInitiated;
	
	FGameplayTagContainer AssetTags;
	AssetTags.AddTag(AuraGameplayTags::Ability_HitReact);
	SetAssetTags(AssetTags);
}

#pragma region Overrides
void UHitReactAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	const ICombatInterface* CombatInterface = Cast<ICombatInterface>(GetAvatarActorFromActorInfo());
	UAnimMontage* HitReactMontage = CombatInterface ? CombatInterface->GetHitReactMontage() : nullptr;
	
	if (!HitReactEffectClass || !HitReactMontage)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	
	ActiveHitReactEffectHandle = ApplyGameplayEffectToOwner(
		Handle, ActorInfo, ActivationInfo, HitReactEffectClass.GetDefaultObject(), GetAbilityLevel());
	
	if (UAbilityTask_PlayMontageAndWait* HitReactMontageTask =
		UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, HitReactMontage))
	{
		HitReactMontageTask->OnBlendOut.AddDynamic(this, &ThisClass::OnHitReactMontageTaskFinished);
		HitReactMontageTask->OnCompleted.AddDynamic(this, &ThisClass::OnHitReactMontageTaskFinished);
		HitReactMontageTask->OnInterrupted.AddDynamic(this, &ThisClass::OnHitReactMontageTaskCancelled);
		HitReactMontageTask->OnCancelled.AddDynamic(this, &ThisClass::OnHitReactMontageTaskCancelled);
		HitReactMontageTask->ReadyForActivation();
	}
	else
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
	}
}

void UHitReactAbility::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	if (ActiveHitReactEffectHandle.IsValid())
	{
		if (UAbilitySystemComponent* AbilitySystemComponent = GetAbilitySystemComponentFromActorInfo())
		{
			AbilitySystemComponent->RemoveActiveGameplayEffect(ActiveHitReactEffectHandle);
		}
		ActiveHitReactEffectHandle.Invalidate();
	}
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}
#pragma endregion

#pragma region Task Callbacks
void UHitReactAbility::OnHitReactMontageTaskFinished()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UHitReactAbility::OnHitReactMontageTaskCancelled()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}
#pragma endregion
