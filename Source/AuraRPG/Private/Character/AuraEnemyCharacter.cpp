// No Copyright.

#include "Character/AuraEnemyCharacter.h"
#include "AuraRPG/AuraRPG.h"
#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "Components/WidgetComponent.h"
#include "UI/UserWidget/ProgressBar/ProgressBarWidget.h"
#include "AbilitySystem/AuraAbilitySystemLibrary.h"

AAuraEnemyCharacter::AAuraEnemyCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	
	GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	
	AbilitySystemComponent = CreateDefaultSubobject<UAuraAbilitySystemComponent>("AuraAbilitySystemComp");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
	
	AttributeSet = CreateDefaultSubobject<UAuraAttributeSet>("AuraAttributeSet");
	
	HealthBarWidget = CreateDefaultSubobject<UWidgetComponent>("WidgetComp");
	HealthBarWidget->SetupAttachment(GetRootComponent());
}

void AAuraEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	InitAbilityCharacterInfo();
	
	if (UProgressBarWidget* HealthBar = Cast<UProgressBarWidget>(HealthBarWidget->GetUserWidgetObject()))
	{
		OnAttributeValueChangeDelegate.AddUObject(HealthBar, &UProgressBarWidget::AttributeValueChangeReceived);
		BroadcastInitialValues();
	}
}

void AAuraEnemyCharacter::InitAbilityCharacterInfo()
{
	if (!AbilitySystemComponent) return;
	AbilitySystemComponent->InitAbilityActorInfo(this, this);
	InitDefaultAttributes(AbilitySystemComponent);
	BindCallbackToDependencies();
}

void AAuraEnemyCharacter::InitDefaultAttributes(UAbilitySystemComponent* SourceASC)
{
	if (!CharacterClassTag.IsValid() || !SourceASC || !HasAuthority()) return;
	
	const UCharacterClassInfoDataAsset* EnemyClassInfo =
		UAuraAbilitySystemLibrary::GetEnemyClassInfo(this);
	if (!EnemyClassInfo) return;
	
	UAuraAbilitySystemLibrary::InitializeDefaultAttributes(
		EnemyClassInfo, CharacterClassTag, GetCharacterLevel(), SourceASC);
}

void AAuraEnemyCharacter::BroadcastInitialValues() const
{
	const UAuraAttributeSet* AuraAttributeSet = Cast<UAuraAttributeSet>(GetAttributeSet());
	if (!AuraAttributeSet) return;
	
	for (const auto& Pair : AuraAttributeSet->TagsToAttributes)
	{
		OnAttributeValueChangeDelegate.Broadcast(Pair.Key, Pair.Value().GetNumericValue(AuraAttributeSet));
	}
}

void AAuraEnemyCharacter::BindCallbackToDependencies() const
{
	const UAuraAttributeSet* AuraAttributeSet = Cast<UAuraAttributeSet>(GetAttributeSet());
	UAuraAbilitySystemComponent* AuraASC = Cast<UAuraAbilitySystemComponent>(GetAbilitySystemComponent());
	
	if (!AuraAttributeSet || !AuraASC) return;
	
	for (const auto& Pair : AuraAttributeSet->TagsToAttributes)
	{
		AuraASC->GetGameplayAttributeValueChangeDelegate(Pair.Value()).AddLambda(
			[this, AttributeTag = Pair.Key](const FOnAttributeChangeData& Data){
				OnAttributeValueChangeDelegate.Broadcast(AttributeTag, Data.NewValue);
		});
	}
}

UAbilitySystemComponent* AAuraEnemyCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

UAttributeSet* AAuraEnemyCharacter::GetAttributeSet() const
{
	return AttributeSet;
}

int32 AAuraEnemyCharacter::GetCharacterLevel() const
{
	return EnemyLevel;
}

void AAuraEnemyCharacter::HighlightEnemy()
{
	GetMesh()->SetRenderCustomDepth(true);
	GetMesh()->SetCustomDepthStencilValue(CUSTOM_DEPTH_RED);
	
	if (!WeaponMesh) return;
	WeaponMesh->SetRenderCustomDepth(true);
	WeaponMesh->SetCustomDepthStencilValue(CUSTOM_DEPTH_RED);
}

void AAuraEnemyCharacter::UnhighlightEnemy()
{
	GetMesh()->SetRenderCustomDepth(false);
	
	if (!WeaponMesh) return;
	WeaponMesh->SetRenderCustomDepth(false);
}
