// No Copyright.

#include "Character/AuraEnemyCharacter.h"

#include "Components/CapsuleComponent.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"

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
	HealthBarComponent->SetVisibility(false);
}

#pragma region Overrides
void AAuraEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	if (bDead) return;
	
	if (UCharacterMovementComponent* MovementComponent = GetCharacterMovement())
	{
		MovementComponent->MaxWalkSpeed = BaseWalkSpeed;
	}
	
	InitAbilityCharacterInfo();
	InitHealthBar();
}
#pragma endregion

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
void AAuraEnemyCharacter::BindCallbackToDependencies()
{
	UAuraAbilitySystemComponent* AuraASC = Cast<UAuraAbilitySystemComponent>(GetAbilitySystemComponent());
	if (!AuraASC) return;
	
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

void AAuraEnemyCharacter::HandleDeath()
{
	UnhighlightEnemy();
	HideHealthBar();
	
	Super::HandleDeath();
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

#pragma region Health Bar
void AAuraEnemyCharacter::InitHealthBar()
{
	if (!HealthBarComponent || GetNetMode() == NM_DedicatedServer || bDead) return;
	
	const UAuraAttributeSet* AuraAS = Cast<UAuraAttributeSet>(GetAttributeSet());
	UAuraAbilitySystemComponent* AuraASC = Cast<UAuraAbilitySystemComponent>(GetAbilitySystemComponent());
	if (!AuraAS || !AuraASC) return;
	
	if (const UCapsuleComponent* Capsule = GetCapsuleComponent())
	{
		HealthBarComponent->SetRelativeLocation(FVector(0.f, 0.f, Capsule->GetUnscaledCapsuleHalfHeight()));
	}
	
	if (BindHealthBarAttributes(AuraAS, AuraASC))
	{
		ShowHealthBar();
	}
}

bool AAuraEnemyCharacter::BindHealthBarAttributes(const UAuraAttributeSet* AuraAS, UAuraAbilitySystemComponent* AuraASC)
{
	if (!HealthBarComponent || !AuraAS || !AuraASC) return false;
	
	HealthBarComponent->InitWidget();
	UProgressBarWidget* HealthBar = Cast<UProgressBarWidget>(HealthBarComponent->GetUserWidgetObject());
	if (!HealthBar) return false;
	
	LastKnownHealth = AuraAS->GetHealth();
	TWeakObjectPtr<UProgressBarWidget> WeakBar = HealthBar;
	
	for (const auto& Pair : AuraAS->TagsToAttributes)
	{
		const bool bIsHealth = Pair.Value() == UAuraAttributeSet::GetHealthAttribute();
		HealthBar->AttributeValueChangeReceived(Pair.Key, Pair.Value().GetNumericValue(AuraAS));
		
		AuraASC->GetGameplayAttributeValueChangeDelegate(Pair.Value()).AddWeakLambda(
			this, [this, WeakBar, Tag = Pair.Key, bIsHealth](const FOnAttributeChangeData& Data){
				if (UProgressBarWidget* Bar = WeakBar.Get()) Bar->AttributeValueChangeReceived(Tag, Data.NewValue);
				if (bIsHealth) HandleHealthChanged(Data.NewValue);
		});
	}
	return true;
}

void AAuraEnemyCharacter::HandleHealthChanged(float NewHealth)
{
	const float PreviousHealth = LastKnownHealth;
	LastKnownHealth = NewHealth;
	
	if (NewHealth >= PreviousHealth || NewHealth <= 0.f) return;
	
	ShowHealthBar();
}

void AAuraEnemyCharacter::ShowHealthBar()
{
	if (bDead || !HealthBarComponent) return;
	
	HealthBarComponent->SetVisibility(true);
	GetWorldTimerManager().SetTimer(
		HealthBarHideTimerHandle, this, &ThisClass::HideHealthBar, VisibilityDuration, false);
}

void AAuraEnemyCharacter::HideHealthBar()
{
	if (GetWorld())
	{
		GetWorldTimerManager().ClearTimer(HealthBarHideTimerHandle);
	}
	
	if (HealthBarComponent)
	{
		HealthBarComponent->SetVisibility(false);
	}
}
#pragma endregion
