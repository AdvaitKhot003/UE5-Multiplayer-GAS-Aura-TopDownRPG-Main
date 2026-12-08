// No Copyright.

#include "Character/AuraEnemyCharacter.h"
#include "AuraRPG/AuraRPG.h"
#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "Components/WidgetComponent.h"
#include "UI/UserWidget/ProgressBar/ProgressBarWidget.h"
#include "AbilitySystem/AuraAbilitySystemLibrary.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameplayTags/AuraGameplayTags.h"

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
	
	GetCharacterMovement()->MaxWalkSpeed = BaseWalkSpeed;
	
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
	UAuraAbilitySystemLibrary::GiveStartupAbilities(this, AbilitySystemComponent, false);
	BindAttributeSetCallbacks();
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

void AAuraEnemyCharacter::BindCallbackToDependencies()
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
	
	AuraASC->RegisterGameplayTagEvent(
		AuraGameplayTags::Effect_Ability_HitReact, EGameplayTagEventType::NewOrRemoved).AddUObject(
			this, &ThisClass::EnemyHitReactTagCountChanged);
}

void AAuraEnemyCharacter::EnemyHitReactTagCountChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	bIsHitReacting = NewCount > 0;
	GetCharacterMovement()->MaxWalkSpeed = bIsHitReacting ? 0.f : BaseWalkSpeed;
}

void AAuraEnemyCharacter::Die()
{
	SetLifeSpan(LifeSpan);
	Super::Die();
}

void AAuraEnemyCharacter::MulticastHandleDeath_Implementation()
{
	UnhighlightEnemy();
	
	if (HealthBarWidget)
	{
		HealthBarWidget->SetVisibility(false);
	}
	
	Super::MulticastHandleDeath_Implementation();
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
