// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "CombatInterface.generated.h"

class UAnimMontage;

UINTERFACE(MinimalAPI)
class UCombatInterface : public UInterface
{
	GENERATED_BODY()
};

class AURARPG_API ICombatInterface
{
	GENERATED_BODY()
	
public:
#pragma region Combat
	virtual int32 GetCharacterLevel() const;
	virtual FVector GetCombatWeaponSocketLocation() const;
	virtual UAnimMontage* GetHitReactMontage() const;
#pragma endregion
	
#pragma region Motion Warping
	virtual void SetMotionWarpTarget(const FVector& TargetLocation);
	virtual void ClearMotionWarpTarget();
#pragma endregion
};
