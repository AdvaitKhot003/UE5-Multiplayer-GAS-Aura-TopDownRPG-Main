// No Copyright.

#include "Interface/CombatInterface.h"

int32 ICombatInterface::GetCharacterLevel() const
{
	return 0;
}

FVector ICombatInterface::GetCombatWeaponSocketLocation() const
{
	return FVector::ZeroVector;
}

void ICombatInterface::SetMotionWarpTarget(const FVector& TargetLocation)
{
	
}

void ICombatInterface::ClearMotionWarpTarget()
{
	
}

UAnimMontage* ICombatInterface::GetHitReactMontage() const
{
	return nullptr;
}
