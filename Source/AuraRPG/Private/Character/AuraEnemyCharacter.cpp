// No Copyright.

#include "Character/AuraEnemyCharacter.h"

#include "Components/CapsuleComponent.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "AbilitySystem/AuraAbilitySystemLibrary.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "AuraRPG/AuraRPG.h"
#include "GameplayTags/AuraGameplayTags.h"
#include "UI/UserWidget/ProgressBar/ProgressBarWidget.h"

AAuraEnemyCharacter::AAuraEnemyCharacter()
{
	GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	
	AbilitySystemComponent = CreateDefaultSubobject<UAuraAbilitySystemComponent>("AuraAbilitySystemComp");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
	
	AttributeSet = CreateDefaultSubobject<UAuraAttributeSet>("AuraAttributeSet");
	
	HealthBarComponent = CreateDefaultSubobject<UWidgetComponent>("WidgetComp");
	HealthBarComponent->SetupAttachment(GetRootComponent());
}

void AAuraEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	if (UCharacterMovementComponent* MovementComponent = GetCharacterMovement())
	{
		MovementComponent->MaxWalkSpeed = BaseWalkSpeed;
	}
	
	InitAbilityCharacterInfo();
	
	if (HealthBarComponent)
	{
		if (const UCapsuleComponent* Capsule = GetCapsuleComponent())
		{
			HealthBarComponent->SetRelativeLocation(FVector(0.f, 0.f, Capsule->GetUnscaledCapsuleHalfHeight()));
		}
		
		if (UProgressBarWidget* HealthBar = Cast<UProgressBarWidget>(HealthBarComponent->GetUserWidgetObject()))
		{
			OnAttributeValueChangeDelegate.AddUObject(HealthBar, &UProgressBarWidget::AttributeValueChangeReceived);
			BroadcastInitialValues();
		}
	}
}

#pragma region Enemy Interface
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
#pragma endregion

#pragma region Combat Interface
int32 AAuraEnemyCharacter::GetCharacterLevel() const
{
	return EnemyLevel;
}
#pragma endregion

#pragma region Attribute Callbacks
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
		AuraASC->GetGameplayAttributeValueChangeDelegate(Pair.Value()).AddWeakLambda(
			this, [this, AttributeTag = Pair.Key](const FOnAttributeChangeData& Data){
				OnAttributeValueChangeDelegate.Broadcast(AttributeTag, Data.NewValue);
		});
	}
	
	AuraASC->RegisterGameplayTagEvent(
		AuraGameplayTags::Effect_Ability_HitReact, EGameplayTagEventType::NewOrRemoved).AddUObject(
			this, &ThisClass::EnemyHitReactTagCountChanged);
}
#pragma endregion

#pragma region Ability System Initialization
void AAuraEnemyCharacter::InitAbilityCharacterInfo()
{
	if (!AbilitySystemComponent) return;
	AbilitySystemComponent->InitAbilityActorInfo(this, this);
	InitDefaultAttributes(AbilitySystemComponent);
	GrantStartupAbilities(AbilitySystemComponent);
	BindAttributeSetCallbacks();
	BindCallbackToDependencies();
}

void AAuraEnemyCharacter::InitDefaultAttributes(UAbilitySystemComponent* AbilitySystemComp)
{
	if (!CharacterClassTag.IsValid() || !AbilitySystemComp || !HasAuthority()) return;
	
	const UCharacterClassInfoDataAsset* EnemyClassInfo =
		UAuraAbilitySystemLibrary::GetEnemyClassInfo(this);
	
	if (!EnemyClassInfo) return;
	
	UAuraAbilitySystemLibrary::InitializeDefaultAttributes(
		EnemyClassInfo, CharacterClassTag, GetCharacterLevel(), AbilitySystemComp);
}

void AAuraEnemyCharacter::GrantStartupAbilities(UAbilitySystemComponent* AbilitySystemComp)
{
	if (!CharacterClassTag.IsValid() || !AbilitySystemComp || !HasAuthority()) return;
	
	const UCharacterClassInfoDataAsset* EnemyClassInfo =
		UAuraAbilitySystemLibrary::GetEnemyClassInfo(this);
	
	if (!EnemyClassInfo) return;
	
	UAuraAbilitySystemLibrary::GiveStartupAbilities(
		EnemyClassInfo, CharacterClassTag, GetCharacterLevel(), AbilitySystemComp);
}
#pragma endregion

#pragma region Combat & Death
void AAuraEnemyCharacter::Die()
{
	SetLifeSpan(LifeSpan);
	Super::Die();
}

void AAuraEnemyCharacter::MulticastHandleDeath_Implementation()
{
	UnhighlightEnemy();
	
	if (HealthBarComponent)
	{
		HealthBarComponent->SetVisibility(false);
	}
	
	Super::MulticastHandleDeath_Implementation();
}
#pragma endregion

#pragma region GameplayEffect Callbacks
void AAuraEnemyCharacter::EnemyHitReactTagCountChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	if (bDead) return;
	bIsHitReacting = NewCount > 0;
	
	if (UCharacterMovementComponent* MovementComponent = GetCharacterMovement())
	{
		MovementComponent->MaxWalkSpeed = bIsHitReacting ? 0.f : BaseWalkSpeed;
	}
}
#pragma endregion
