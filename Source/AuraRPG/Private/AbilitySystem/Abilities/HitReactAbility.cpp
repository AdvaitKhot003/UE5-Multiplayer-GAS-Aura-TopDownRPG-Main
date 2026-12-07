// No Copyright.

#include "AbilitySystem/Abilities/HitReactAbility.h"
#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Interface/CombatInterface.h"
#include "GameplayTags/AuraGameplayTags.h"

UHitReactAbility::UHitReactAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	bRetriggerInstancedAbility = true;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerInitiated;
	
	FGameplayTagContainer AssetTags;
	AssetTags.AddTag(AuraGameplayTags::Ability_HitReact);
	SetAssetTags(AssetTags);
}

void UHitReactAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	check(HitReactEffectClass);
	
	ActiveHitReactEffectHandle = ApplyGameplayEffectToOwner(
		Handle, ActorInfo, ActivationInfo, HitReactEffectClass.GetDefaultObject(), GetAbilityLevel());
	
	const ICombatInterface* CombatInterface = Cast<ICombatInterface>(GetAvatarActorFromActorInfo());
	UAnimMontage* HitReactMontage = CombatInterface ? CombatInterface->GetHitReactMontage() : nullptr;
	
	if (!HitReactMontage)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	
	UAbilityTask_PlayMontageAndWait* HitReactMontageTask =
		UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, HitReactMontage);
	
	HitReactMontageTask->OnBlendOut.AddDynamic(this, &UHitReactAbility::OnHitReactMontageTaskFinished);
	HitReactMontageTask->OnCompleted.AddDynamic(this, &UHitReactAbility::OnHitReactMontageTaskFinished);
	HitReactMontageTask->OnInterrupted.AddDynamic(this, &UHitReactAbility::OnHitReactMontageTaskCancelled);
	HitReactMontageTask->OnCancelled.AddDynamic(this, &UHitReactAbility::OnHitReactMontageTaskCancelled);
	HitReactMontageTask->ReadyForActivation();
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

void UHitReactAbility::OnHitReactMontageTaskFinished()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UHitReactAbility::OnHitReactMontageTaskCancelled()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}
