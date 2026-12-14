// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "AuraAnimInstance.generated.h"

class AAuraCharacterBase;
class UCharacterMovementComponent;

UCLASS()
class AURARPG_API UAuraAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
public:
#pragma region Overrides
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;
#pragma endregion
	
protected:
#pragma region Locomotion (Worker Thread)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Aura|Locomotion")
	float GroundSpeed = 0.f;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Aura|Locomotion")
	bool bHasAcceleration = false;
#pragma endregion
	
private:
#pragma region References
	UPROPERTY(Transient)
	TObjectPtr<AAuraCharacterBase> AuraCharacterBase;
	
	UPROPERTY(Transient)
	TObjectPtr<UCharacterMovementComponent> AuraMovementComponent;
#pragma endregion
	
#pragma region Cached Data (Game Thread)
	float CachedGroundSpeed = 0.f;
	bool bCachedHasAcceleration = false;
#pragma endregion
};
