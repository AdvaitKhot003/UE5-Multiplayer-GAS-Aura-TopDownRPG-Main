// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "CombatInterface.generated.h"

UINTERFACE()
class UCombatInterface : public UInterface
{
	GENERATED_BODY()
};

class AURARPG_API ICombatInterface
{
	GENERATED_BODY()
	
public:
	virtual int32 GetCharacterLevel() const;
	virtual FVector GetCombatWeaponSocketLocation() const;
	
	virtual void SetMotionWarpTarget(const FVector& TargetLocation);
	virtual void ClearMotionWarpTarget();
	
	virtual UAnimMontage* GetHitReactMontage() const;
};
