// No Copyright.

#include "Interface/CombatInterface.h"

#pragma region Combat
int32 ICombatInterface::GetCharacterLevel() const
{
	return 0;
}

FVector ICombatInterface::GetCombatWeaponSocketLocation() const
{
	return FVector::ZeroVector;
}

UAnimMontage* ICombatInterface::GetHitReactMontage() const
{
	return nullptr;
}
#pragma endregion

#pragma region Motion Warping
void ICombatInterface::SetMotionWarpTarget(const FVector& TargetLocation)
{
	
}

void ICombatInterface::ClearMotionWarpTarget()
{
	
}
#pragma endregion
