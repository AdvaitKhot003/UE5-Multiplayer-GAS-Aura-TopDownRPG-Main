// No Copyright.

#include "Player/AuraPlayerController.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "Components/SplineComponent.h"
#include "EnhancedInputSubsystems.h"
#include "NavigationPath.h"
#include "NavigationSystem.h"

#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "EnhancedInput/AuraEnhancedInputComponent.h"
#include "GameplayTags/AuraGameplayTags.h"
#include "Interface/EnemyInterface.h"
#include "UI/WidgetComponent/DamageTextComponent.h"

AAuraPlayerController::AAuraPlayerController()
{
	bReplicates = true;
	
	Spline = CreateDefaultSubobject<USplineComponent>("SplineComp");
}

#pragma region Overrides
void AAuraPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);
	
	if (!IsLocalPlayerController()) return;
	
	TraceUnderCursor();
	AutoRun();
}

void AAuraPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	if (!IsLocalPlayerController() || !AuraInputDataAsset) return;
	
	const ULocalPlayer* LocalPlayer = GetLocalPlayer();
	if (!LocalPlayer) return;
	
	UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);
	if (!Subsystem) return;
	
	for (const UInputMappingContext* InputMappingContext : AuraInputDataAsset->InputMappingContexts)
	{
		if (!InputMappingContext) continue;
		Subsystem->AddMappingContext(InputMappingContext, 0);
	}
	
	SetShowMouseCursor(true);
	DefaultMouseCursor = EMouseCursor::Default;
	
	FInputModeGameAndUI InputModeData;
	InputModeData.SetHideCursorDuringCapture(false);
	InputModeData.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(InputModeData);
}

void AAuraPlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (IsValid(DamageTextHost))
	{
		DamageTextHost->Destroy();
		DamageTextHost = nullptr;
	}
	Super::EndPlay(EndPlayReason);
}

void AAuraPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	if (!AuraInputDataAsset) return;
	
	UAuraEnhancedInputComponent* AuraEnhancedInputComponent = Cast<UAuraEnhancedInputComponent>(InputComponent);
	if (!AuraEnhancedInputComponent) return;
	
	AuraEnhancedInputComponent->BindNativeInputAction(AuraInputDataAsset,
		AuraGameplayTags::Input_Move, ETriggerEvent::Triggered, this, &ThisClass::Move);
	
	AuraEnhancedInputComponent->BindNativeInputAction(AuraInputDataAsset,
		AuraGameplayTags::Input_ShiftKey, ETriggerEvent::Started, this, &ThisClass::ShiftKeyPressed);
	
	AuraEnhancedInputComponent->BindNativeInputAction(AuraInputDataAsset,
		AuraGameplayTags::Input_ShiftKey, ETriggerEvent::Completed, this, &ThisClass::ShiftKeyReleased);
	
	AuraEnhancedInputComponent->BindNativeInputAction(AuraInputDataAsset,
		AuraGameplayTags::Input_ShiftKey, ETriggerEvent::Canceled, this, &ThisClass::ShiftKeyReleased);
	
	AuraEnhancedInputComponent->BindAbilityInputAction(AuraInputDataAsset, this,
		&ThisClass::AbilityInputPressed, &ThisClass::AbilityInputHeld, &ThisClass::AbilityInputReleased);
}
#pragma endregion

#pragma region Ability System
UAuraAbilitySystemComponent* AAuraPlayerController::GetAuraAbilitySystemComponent()
{
	if (!AuraAbilitySystemComponent)
	{
		AuraAbilitySystemComponent = Cast<UAuraAbilitySystemComponent>(
			UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn<APawn>()));
	}
	return AuraAbilitySystemComponent;
}
#pragma endregion

#pragma region Input
void AAuraPlayerController::Move(const FInputActionValue& InputActionValue)
{
	bAutoRunning = false;
	
	APawn* ControlledPawn = GetPawn<APawn>();
	if (!ControlledPawn) return;
	
	const FVector2D InputAxisValue = InputActionValue.Get<FVector2D>();
	const FRotator YawRotation(0.f, GetControlRotation().Yaw, 0.f);
	
	if (!FMath::IsNearlyZero(InputAxisValue.X))
	{
		const FVector RightDirection = YawRotation.RotateVector(FVector::RightVector);
		ControlledPawn->AddMovementInput(RightDirection, InputAxisValue.X);
	}
	
	if (!FMath::IsNearlyZero(InputAxisValue.Y))
	{
		const FVector ForwardDirection = YawRotation.RotateVector(FVector::ForwardVector);
		ControlledPawn->AddMovementInput(ForwardDirection, InputAxisValue.Y);
	}
}

void AAuraPlayerController::ShiftKeyPressed()
{
	bShiftKeyDown = true;
}

void AAuraPlayerController::ShiftKeyReleased()
{
	bShiftKeyDown = false;
}

void AAuraPlayerController::AbilityInputPressed(FGameplayTag InInputTag)
{
	if (InInputTag.MatchesTagExact(AuraGameplayTags::Input_LMB))
	{
		bTargeting = ThisHitResultActor != nullptr || bShiftKeyDown;
		bAutoRunning = false;
		PressTime = 0.f;
	}
}

void AAuraPlayerController::AbilityInputHeld(FGameplayTag InInputTag)
{
	UAuraAbilitySystemComponent* AuraASC = GetAuraAbilitySystemComponent();
	if (!AuraASC) return;
	
	if (!InInputTag.MatchesTagExact(AuraGameplayTags::Input_LMB))
	{
		AuraASC->OnAbilityInputHeld(InInputTag);
		return;
	}
	
	if (bTargeting)
	{
		AuraASC->OnAbilityInputHeld(InInputTag);
	}
	else
	{
		PressTime += GetWorld()->GetDeltaSeconds();
		ClickToRun();
	}
}

void AAuraPlayerController::AbilityInputReleased(FGameplayTag InInputTag)
{
	UAuraAbilitySystemComponent* AuraASC = GetAuraAbilitySystemComponent();
	if (!AuraASC) return;
	
	if (!InInputTag.MatchesTagExact(AuraGameplayTags::Input_LMB))
	{
		AuraASC->OnAbilityInputReleased(InInputTag);
		return;
	}
	
	if (bTargeting)
	{
		AuraASC->OnAbilityInputReleased(InInputTag);
	}
	else
	{
		const bool bShortPress = PressTime <= ShortPressThreshold;
		PressTime = 0.f;
		if (!bShortPress) return;
		
		bAutoRunning = BuildAutoRunPath();
	}
}
#pragma endregion

#pragma region Cursor Trace
void AAuraPlayerController::TraceUnderCursor()
{
	GetHitResultUnderCursor(ECC_Visibility, false, CursorHitResult);
	
	LastHitResultActor = ThisHitResultActor;
	ThisHitResultActor = nullptr;
	
	if (CursorHitResult.IsValidBlockingHit())
	{
		ThisHitResultActor = CursorHitResult.GetActor();
	}
	
	if (LastHitResultActor == ThisHitResultActor) return;
	
	if (LastHitResultActor) LastHitResultActor->UnhighlightEnemy();
	if (ThisHitResultActor) ThisHitResultActor->HighlightEnemy();
}
#pragma endregion

#pragma region Click To Move
void AAuraPlayerController::ClickToRun()
{
	if (CursorHitResult.IsValidBlockingHit())
	{
		CachedDestination = CursorHitResult.ImpactPoint;
	}
	
	APawn* ControlledPawn = GetPawn<APawn>();
	if (!ControlledPawn) return;
	
	const FVector CurrentLocation = ControlledPawn->GetActorLocation();
	
	FVector WorldDirection = CachedDestination - CurrentLocation;
	WorldDirection.Z = 0.f;
	WorldDirection = WorldDirection.GetSafeNormal();
	
	if (FVector::Dist2D(CachedDestination, CurrentLocation) > AutoRunAcceptanceRadius)
	{
		ControlledPawn->AddMovementInput(WorldDirection);
	}
}

bool AAuraPlayerController::BuildAutoRunPath()
{
	const APawn* ControlledPawn = GetPawn<APawn>();
	if (!ControlledPawn) return false;
	
	UNavigationPath* NavigationPath = UNavigationSystemV1::FindPathToLocationSynchronously(
		this, ControlledPawn->GetActorLocation(), CachedDestination);
	
	if (!NavigationPath || NavigationPath->PathPoints.Num() < 2) return false;
	
	Spline->ClearSplinePoints(false);
	
	for (const FVector& PathPointLocation : NavigationPath->PathPoints)
	{
		Spline->AddSplinePoint(PathPointLocation, ESplineCoordinateSpace::World, false);
	}
	
	CachedDestination = NavigationPath->PathPoints.Last();
	Spline->UpdateSpline();
	
	return true;
}

void AAuraPlayerController::AutoRun()
{
	if (!bAutoRunning) return;
	
	APawn* ControlledPawn = GetPawn<APawn>();
	if (!ControlledPawn) return;
	
	const FVector LocationOnSpline =
		Spline->FindLocationClosestToWorldLocation(ControlledPawn->GetActorLocation(), ESplineCoordinateSpace::World);
	
	const FVector DirectionOnSpline =
		Spline->FindDirectionClosestToWorldLocation(LocationOnSpline, ESplineCoordinateSpace::World);
	
	ControlledPawn->AddMovementInput(DirectionOnSpline);
	
	if (FVector::Dist(LocationOnSpline, CachedDestination) <= AutoRunAcceptanceRadius)
	{
		bAutoRunning = false;
	}
}
#pragma endregion

#pragma region Damage Floating Text
void AAuraPlayerController::ClientShowDamageNumber_Implementation(const FDamageTextData& DamageTextData)
{
	if (!DamageTextComponentClass || !GetWorld()) return;
	
	if (!IsValid(DamageTextHost))
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		DamageTextHost = GetWorld()->SpawnActor<AActor>(AActor::StaticClass(), SpawnParams);
		if (!DamageTextHost) return;
		
		USceneComponent* Root = NewObject<USceneComponent>(DamageTextHost, TEXT("Root"));
		DamageTextHost->SetRootComponent(Root);
		Root->RegisterComponent();
	}
	
	UDamageTextComponent* DamageTextComponent =
		NewObject<UDamageTextComponent>(DamageTextHost, DamageTextComponentClass);
	if (!DamageTextComponent) return;
	
	DamageTextComponent->SetWorldLocation(DamageTextData.SpawnLocation);
	DamageTextComponent->RegisterComponent();
	DamageTextComponent->SetDamageText(DamageTextData);
}
#pragma endregion
