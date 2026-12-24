// No Copyright.

#include "AbilitySystem/AuraAbilitySystemLibrary.h"

#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "Kismet/GameplayStatics.h"

#include "AbilitySystem/Abilities/AuraGameplayAbility.h"
#include "Data/CharacterClassInfoDataAsset.h"
#include "Game/AuraGameModeBase.h"
#include "Player/AuraPlayerState.h"
#include "Types/AuraAbilityTypes.h"
#include "UI/HUD/AuraHUD.h"
#include "UI/WidgetController/AuraWidgetController.h"

#pragma region Internal Helpers
namespace
{
	AAuraHUD* GetHUDAndParams(const UObject* WorldContextObject, FWidgetControllerParams& OutParams)
	{
		APlayerController* PlayerController = UGameplayStatics::GetPlayerController(WorldContextObject, 0);
		if (!PlayerController) return nullptr;
		
		AAuraPlayerState* AuraPlayerState = PlayerController->GetPlayerState<AAuraPlayerState>();
		AAuraHUD* AuraHUD = PlayerController->GetHUD<AAuraHUD>();
		if (!AuraPlayerState || !AuraHUD) return nullptr;
		
		UAbilitySystemComponent* AbilitySystemComponent = AuraPlayerState->GetAbilitySystemComponent();
		UAttributeSet* AttributeSet = AuraPlayerState->GetAttributeSet();
		if (!AbilitySystemComponent || !AttributeSet) return nullptr;
		
		OutParams = FWidgetControllerParams(PlayerController, AuraPlayerState, AbilitySystemComponent, AttributeSet);
		return AuraHUD;
	}
	
	void ApplyAttributeEffect(UAbilitySystemComponent* AbilitySystemComponent,
		const TSubclassOf<UGameplayEffect>& EffectClass, float Level, const AActor* SourceObject)
	{
		if (!AbilitySystemComponent || !EffectClass) return;
		
		FGameplayEffectContextHandle ContextHandle = AbilitySystemComponent->MakeEffectContext();
		ContextHandle.AddSourceObject(SourceObject);
		
		const FGameplayEffectSpecHandle SpecHandle =
			AbilitySystemComponent->MakeOutgoingSpec(EffectClass, Level, ContextHandle);
		if (!SpecHandle.IsValid()) return;
		
		AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	}
	
	void GrantAbilities(UAbilitySystemComponent* AbilitySystemComponent,
		const TArray<TSubclassOf<UAuraGameplayAbility>>& Abilities, int32 Level)
	{
		if (!AbilitySystemComponent) return;
		
		for (const TSubclassOf<UAuraGameplayAbility>& AbilityClass : Abilities)
		{
			if (!AbilityClass) continue;
			FGameplayAbilitySpec AbilitySpec(AbilityClass, Level);
			
			const UAuraGameplayAbility* AuraAbility = Cast<UAuraGameplayAbility>(AbilitySpec.Ability);
			if (AuraAbility && AuraAbility->StartupAbilityInputTag.IsValid())
			{
				AbilitySpec.GetDynamicSpecSourceTags().AddTag(AuraAbility->StartupAbilityInputTag);
			}
			
			AbilitySystemComponent->GiveAbility(AbilitySpec);
		}
	}
}
#pragma endregion

#pragma region Widget Controllers
UOverlayWidgetController* UAuraAbilitySystemLibrary::GetOverlayWidgetController(const UObject* WorldContextObject)
{
	FWidgetControllerParams Params;
	AAuraHUD* AuraHUD = GetHUDAndParams(WorldContextObject, Params);
	return AuraHUD ? AuraHUD->GetOverlayWidgetController(Params) : nullptr;
}

UAttributeMenuWidgetController* UAuraAbilitySystemLibrary::GetAttributeMenuWidgetController(const UObject* WorldContextObject)
{
	FWidgetControllerParams Params;
	AAuraHUD* AuraHUD = GetHUDAndParams(WorldContextObject, Params);
	return AuraHUD ? AuraHUD->GetAttributeMenuWidgetController(Params) : nullptr;
}
#pragma endregion

#pragma region Character Class Defaults
const UCharacterClassInfoDataAsset* UAuraAbilitySystemLibrary::GetPlayerClassInfo(const UObject* WorldContextObject)
{
	const AAuraGameModeBase* AuraGameMode = Cast<AAuraGameModeBase>(
		UGameplayStatics::GetGameMode(WorldContextObject));
	return AuraGameMode ? AuraGameMode->GetPlayerClassInfo() : nullptr;
}

const UCharacterClassInfoDataAsset* UAuraAbilitySystemLibrary::GetEnemyClassInfo(const UObject* WorldContextObject)
{
	const AAuraGameModeBase* AuraGameMode = Cast<AAuraGameModeBase>(
		UGameplayStatics::GetGameMode(WorldContextObject));
	return AuraGameMode ? AuraGameMode->GetEnemyClassInfo() : nullptr;
}

void UAuraAbilitySystemLibrary::InitializeDefaultAttributes(const UCharacterClassInfoDataAsset* ClassInfoDataAsset,
	const FGameplayTag& CharacterClassTag, float Level, UAbilitySystemComponent* AbilitySystemComponent)
{
	if (!ClassInfoDataAsset || !CharacterClassTag.IsValid()) return;
	if (!AbilitySystemComponent || !AbilitySystemComponent->IsOwnerActorAuthoritative()) return;
	
	const AActor* AvatarActor = AbilitySystemComponent->GetAvatarActor();
	const FCharacterClassInfo& CharacterClassInfo = ClassInfoDataAsset->FindCharacterClassInfoByTag(CharacterClassTag);
	
	ApplyAttributeEffect(AbilitySystemComponent, CharacterClassInfo.PrimaryAttributes, Level, AvatarActor);
	ApplyAttributeEffect(AbilitySystemComponent, ClassInfoDataAsset->SecondaryAttributes, Level, AvatarActor);
	ApplyAttributeEffect(AbilitySystemComponent, ClassInfoDataAsset->ResistanceAttributes, Level, AvatarActor);
	ApplyAttributeEffect(AbilitySystemComponent, ClassInfoDataAsset->VitalAttributes, Level, AvatarActor);
}

void UAuraAbilitySystemLibrary::GiveStartupAbilities(const UCharacterClassInfoDataAsset* ClassInfoDataAsset,
	const FGameplayTag& CharacterClassTag, int32 Level, UAbilitySystemComponent* AbilitySystemComponent)
{
	if (!ClassInfoDataAsset || !CharacterClassTag.IsValid()) return;
	if (!AbilitySystemComponent || !AbilitySystemComponent->IsOwnerActorAuthoritative()) return;
	
	const FCharacterClassInfo& CharacterClassInfo = ClassInfoDataAsset->FindCharacterClassInfoByTag(CharacterClassTag);
	GrantAbilities(AbilitySystemComponent, CharacterClassInfo.StartupAbilities, Level);
	GrantAbilities(AbilitySystemComponent, ClassInfoDataAsset->SharedAbilities, Level);
}
#pragma endregion

#pragma region Combat Defaults
float UAuraAbilitySystemLibrary::GetArmorPenetrationCoefficient(const UObject* WorldContextObject, float Level)
{
	const AAuraGameModeBase* AuraGameMode = Cast<AAuraGameModeBase>(
		UGameplayStatics::GetGameMode(WorldContextObject));
	return AuraGameMode ? AuraGameMode->GetArmorPenetrationCoefficient().GetValueAtLevel(Level) : 0.f;
}

float UAuraAbilitySystemLibrary::GetEffectiveArmorCoefficient(const UObject* WorldContextObject, float Level)
{
	const AAuraGameModeBase* AuraGameMode = Cast<AAuraGameModeBase>(
		UGameplayStatics::GetGameMode(WorldContextObject));
	return AuraGameMode ? AuraGameMode->GetEffectiveArmorCoefficient().GetValueAtLevel(Level) : 0.f;
}

float UAuraAbilitySystemLibrary::GetCriticalHitResistanceCoefficient(const UObject* WorldContextObject, float Level)
{
	const AAuraGameModeBase* AuraGameMode = Cast<AAuraGameModeBase>(
		UGameplayStatics::GetGameMode(WorldContextObject));
	return AuraGameMode ? AuraGameMode->GetCriticalHitResistanceCoefficient().GetValueAtLevel(Level) : 0.f;
}
#pragma endregion

#pragma region Custom Gameplay Effect Context
bool UAuraAbilitySystemLibrary::GetIsBlockedHit(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FGameplayEffectContext* BaseContext = EffectContextHandle.Get())
	{
		if (!BaseContext->GetScriptStruct()->IsChildOf(FAuraGameplayEffectContext::StaticStruct())) return false;
		return static_cast<const FAuraGameplayEffectContext*>(BaseContext)->GetIsBlockedHit();
	}
	return false;
}

bool UAuraAbilitySystemLibrary::GetIsCriticalHit(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FGameplayEffectContext* BaseContext = EffectContextHandle.Get())
	{
		if (!BaseContext->GetScriptStruct()->IsChildOf(FAuraGameplayEffectContext::StaticStruct())) return false;
		return static_cast<const FAuraGameplayEffectContext*>(BaseContext)->GetIsCriticalHit();
	}
	return false;
}

void UAuraAbilitySystemLibrary::SetIsBlockedHit(FGameplayEffectContextHandle& EffectContextHandle, bool bInIsBlockedHit)
{
	if (FGameplayEffectContext* BaseContext = EffectContextHandle.Get())
	{
		if (!BaseContext->GetScriptStruct()->IsChildOf(FAuraGameplayEffectContext::StaticStruct())) return;
		static_cast<FAuraGameplayEffectContext*>(BaseContext)->SetIsBlockedHit(bInIsBlockedHit);
	}
}

void UAuraAbilitySystemLibrary::SetIsCriticalHit(FGameplayEffectContextHandle& EffectContextHandle, bool bInIsCriticalHit)
{
	if (FGameplayEffectContext* BaseContext = EffectContextHandle.Get())
	{
		if (!BaseContext->GetScriptStruct()->IsChildOf(FAuraGameplayEffectContext::StaticStruct())) return;
		static_cast<FAuraGameplayEffectContext*>(BaseContext)->SetIsCriticalHit(bInIsCriticalHit);
	}
}
#pragma endregion
