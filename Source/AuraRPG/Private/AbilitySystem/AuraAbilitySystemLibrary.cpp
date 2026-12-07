// No Copyright.

#include "AbilitySystem/AuraAbilitySystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Player/AuraPlayerState.h"
#include "UI/HUD/AuraHUD.h"
#include "UI/WidgetController/AuraWidgetController.h"
#include "GameplayEffect.h"
#include "AbilitySystemComponent.h"
#include "Data/CharacterClassInfoDataAsset.h"
#include "Game/AuraGameModeBase.h"
#include "AbilitySystem/Abilities/AuraGameplayAbility.h"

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
}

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

const UCharacterClassInfoDataAsset* UAuraAbilitySystemLibrary::GetPlayerClassInfo(const UObject* WorldContextObject)
{
	const AAuraGameModeBase* AuraGameMode = Cast<AAuraGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	return AuraGameMode ? AuraGameMode->GetPlayerClassInfo() : nullptr;
}

const UCharacterClassInfoDataAsset* UAuraAbilitySystemLibrary::GetEnemyClassInfo(const UObject* WorldContextObject)
{
	const AAuraGameModeBase* AuraGameMode = Cast<AAuraGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	return AuraGameMode ? AuraGameMode->GetEnemyClassInfo() : nullptr;
}

void UAuraAbilitySystemLibrary::InitializeDefaultAttributes(const UCharacterClassInfoDataAsset* ClassInfoDataAsset,
	const FGameplayTag& CharacterClassTag, float Level, UAbilitySystemComponent* AbilitySystemComponent)
{
	if (!ClassInfoDataAsset || !CharacterClassTag.IsValid()) return;
	if (!AbilitySystemComponent || !AbilitySystemComponent->IsOwnerActorAuthoritative()) return;
	
	const AActor* AvatarActor = AbilitySystemComponent->GetAvatarActor();
	const FCharacterClassInfo CharacterClassInfo = ClassInfoDataAsset->FindCharacterClassInfoByTag(CharacterClassTag);
	
	ApplyAttributeEffect(AbilitySystemComponent, CharacterClassInfo.PrimaryAttributes, Level, AvatarActor);
	ApplyAttributeEffect(AbilitySystemComponent, ClassInfoDataAsset->SecondaryAttributes, Level, AvatarActor);
	ApplyAttributeEffect(AbilitySystemComponent, ClassInfoDataAsset->VitalAttributes, Level, AvatarActor);
}

void UAuraAbilitySystemLibrary::GiveStartupAbilities(
	const UObject* WorldContextObject, UAbilitySystemComponent* AbilitySystemComponent, bool bIsPlayer)
{
	if (!AbilitySystemComponent || !AbilitySystemComponent->IsOwnerActorAuthoritative()) return;
	
	const AAuraGameModeBase* AuraGameMode = Cast<AAuraGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (AuraGameMode == nullptr) return;
	
	const UCharacterClassInfoDataAsset* CharacterClassInfoDataAsset =
		bIsPlayer ? AuraGameMode->GetPlayerClassInfo() : AuraGameMode->GetEnemyClassInfo();
	if (CharacterClassInfoDataAsset == nullptr) return;
	
	for (const TSubclassOf<UAuraGameplayAbility>& AbilityClass : CharacterClassInfoDataAsset->SharedAbilities)
	{
		if (!AbilityClass) continue;
		
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass, 1);
		AbilitySystemComponent->GiveAbility(AbilitySpec);
	}
}
