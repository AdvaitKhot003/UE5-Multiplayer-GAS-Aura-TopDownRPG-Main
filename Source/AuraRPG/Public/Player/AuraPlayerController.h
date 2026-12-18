// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GameplayTagContainer.h"
#include "Engine/NetSerialization.h"
#include "AuraPlayerController.generated.h"

class IEnemyInterface;
class UAuraAbilitySystemComponent;
class UAuraInputDataAsset;
class UDamageTextComponent;
class USplineComponent;
struct FInputActionValue;

UCLASS()
class AURARPG_API AAuraPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	AAuraPlayerController();
	
#pragma region Overrides
	virtual void PlayerTick(float DeltaTime) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
#pragma endregion
	
#pragma region Damage Floating Text
	UFUNCTION(Client, Unreliable)
	void ClientShowDamageNumber(float DamageValue, FVector_NetQuantize Location);
#pragma endregion
	
protected:
#pragma region Overrides
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
#pragma endregion
	
private:
#pragma region Components
	UPROPERTY(VisibleAnywhere, Category = "Aura|Movement")
	TObjectPtr<USplineComponent> Spline;
#pragma endregion
	
#pragma region Ability System
	UPROPERTY(Transient)
	TObjectPtr<UAuraAbilitySystemComponent> AuraAbilitySystemComponent;
	
	UAuraAbilitySystemComponent* GetAuraAbilitySystemComponent();
#pragma endregion
	
#pragma region Input
	UPROPERTY(EditDefaultsOnly, Category = "Aura|DataAsset")
	TObjectPtr<UAuraInputDataAsset> AuraInputDataAsset;
	
	bool bShiftKeyDown = false;
	
	void Move(const FInputActionValue& InputActionValue);
	
	void ShiftKeyPressed();
	void ShiftKeyReleased();
	
	void AbilityInputPressed(FGameplayTag InInputTag);
	void AbilityInputHeld(FGameplayTag InInputTag);
	void AbilityInputReleased(FGameplayTag InInputTag);
#pragma endregion
	
#pragma region Cursor Trace
	FHitResult CursorHitResult;
	
	UPROPERTY(Transient)
	TScriptInterface<IEnemyInterface> LastHitResultActor;
	
	UPROPERTY(Transient)
	TScriptInterface<IEnemyInterface> ThisHitResultActor;
	
	void TraceUnderCursor();
#pragma endregion
	
#pragma region Click To Move
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Movement")
	float ShortPressThreshold = 0.3f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Movement")
	float AutoRunAcceptanceRadius = 50.f;
	
	FVector CachedDestination = FVector::ZeroVector;
	bool bAutoRunning = false;
	bool bTargeting = false;
	float PressTime = 0.f;
	
	void ClickToRun();
	bool BuildAutoRunPath();
	void AutoRun();
#pragma endregion
	
#pragma region Damage Floating Text
	UPROPERTY(EditDefaultsOnly, Category = "Aura|UI")
	TSubclassOf<UDamageTextComponent> DamageTextComponentClass;
	
	UPROPERTY(Transient)
	TObjectPtr<AActor> DamageTextHost;
#pragma endregion
};
