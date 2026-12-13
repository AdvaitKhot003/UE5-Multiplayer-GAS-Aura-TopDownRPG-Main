// No Copyright.

#include "Character/AuraPlayerCharacter.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"

#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "AbilitySystem/AuraAbilitySystemLibrary.h"
#include "Player/AuraPlayerState.h"
#include "UI/HUD/AuraHUD.h"

AAuraPlayerCharacter::AAuraPlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>("SpringArmComp");
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->SetRelativeRotation(FRotator(-45.f, 0.f, 0.f));
	CameraBoom->TargetArmLength = 750.f;
	CameraBoom->bUsePawnControlRotation = false;
	CameraBoom->bInheritPitch = false;
	CameraBoom->bInheritYaw = false;
	CameraBoom->bInheritRoll = false;
	CameraBoom->bDoCollisionTest = false;
	
	CameraBoom->bEnableCameraLag = true;
	CameraBoom->CameraLagSpeed = 15.f;
	CameraBoom->CameraLagMaxDistance = 45.f;
	CameraBoom->bUseCameraLagSubstepping = true;
	CameraBoom->CameraLagMaxTimeStep = 1.f / 60.f;
	CameraBoom->bEnableCameraRotationLag = false;
	
	FollowCamera = CreateDefaultSubobject<UCameraComponent>("CameraComp");
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
	
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->bUseControllerDesiredRotation = false;
	GetCharacterMovement()->bSnapToPlaneAtStart = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->GroundFriction = 10.f;
}

void AAuraPlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	InitAbilityCharacterInfo();
}

void AAuraPlayerCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	
	InitAbilityCharacterInfo();
}

#pragma region Ability System Interface
UAbilitySystemComponent* AAuraPlayerCharacter::GetAbilitySystemComponent() const
{
	const AAuraPlayerState* AuraPlayerState = GetPlayerState<AAuraPlayerState>();
	return AuraPlayerState ? AuraPlayerState->GetAbilitySystemComponent() : nullptr;
}

UAttributeSet* AAuraPlayerCharacter::GetAttributeSet() const
{
	const AAuraPlayerState* AuraPlayerState = GetPlayerState<AAuraPlayerState>();
	return AuraPlayerState ? AuraPlayerState->GetAttributeSet() : nullptr;
}
#pragma endregion

#pragma region Combat Interface
int32 AAuraPlayerCharacter::GetCharacterLevel() const
{
	const AAuraPlayerState* AuraPlayerState = GetPlayerState<AAuraPlayerState>();
	return AuraPlayerState ? AuraPlayerState->GetPlayerLevel() : 0;
}
#pragma endregion

#pragma region Ability System Initialization
void AAuraPlayerCharacter::InitAbilityCharacterInfo()
{
	AAuraPlayerState* AuraPlayerState = GetPlayerState<AAuraPlayerState>();
	if (!AuraPlayerState) return;
	
	AbilitySystemComponent = GetAbilitySystemComponent();
	AttributeSet = GetAttributeSet();
	
	if (!AbilitySystemComponent || !AttributeSet) return;
	
	AbilitySystemComponent->InitAbilityActorInfo(AuraPlayerState, this);
	InitDefaultAttributes(AbilitySystemComponent);
	GrantStartupAbilities(AbilitySystemComponent);
	
	UAuraAbilitySystemComponent* AuraAbilitySystemComponent = Cast<UAuraAbilitySystemComponent>(AbilitySystemComponent);
	if (!AuraAbilitySystemComponent) return;
	AuraAbilitySystemComponent->InitAbilityActorInfoSet();
	
	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (!PlayerController) return;
	
	AAuraHUD* AuraHUD = Cast<AAuraHUD>(PlayerController->GetHUD());
	if (!AuraHUD) return;
	
	AuraHUD->InitOverlay(PlayerController, AuraPlayerState, AbilitySystemComponent, AttributeSet);
}

void AAuraPlayerCharacter::InitDefaultAttributes(UAbilitySystemComponent* AbilitySystemComp)
{
	if (!CharacterClassTag.IsValid() || !AbilitySystemComp || !HasAuthority()) return;
	
	const UCharacterClassInfoDataAsset* PlayerClassInfo =
		UAuraAbilitySystemLibrary::GetPlayerClassInfo(this);
	
	if (!PlayerClassInfo) return;
	
	UAuraAbilitySystemLibrary::InitializeDefaultAttributes(
		PlayerClassInfo, CharacterClassTag, GetCharacterLevel(), AbilitySystemComp);
}

void AAuraPlayerCharacter::GrantStartupAbilities(UAbilitySystemComponent* AbilitySystemComp)
{
	if (!CharacterClassTag.IsValid() || !AbilitySystemComp || !HasAuthority()) return;
	
	const UCharacterClassInfoDataAsset* PlayerClassInfo =
		UAuraAbilitySystemLibrary::GetPlayerClassInfo(this);
	
	if (!PlayerClassInfo) return;
	
	UAuraAbilitySystemLibrary::GiveStartupAbilities(
		PlayerClassInfo, CharacterClassTag, GetCharacterLevel(), AbilitySystemComp);
}
#pragma endregion
