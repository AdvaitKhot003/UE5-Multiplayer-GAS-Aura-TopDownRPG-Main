// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "Engine/NetSerialization.h"
#include "GameplayEffectTypes.h"
#include "AuraAbilityTypes.generated.h"

#pragma region DamageTextData
USTRUCT()
struct FDamageTextData
{
	GENERATED_BODY()
	
	UPROPERTY()
	float DamageMagnitude = 0.f;
	
	UPROPERTY()
	FVector_NetQuantize SpawnLocation = FVector::ZeroVector;
	
	UPROPERTY()
	bool bBlockedHit = false;
	
	UPROPERTY()
	bool bCriticalHit = false;
};
#pragma endregion

USTRUCT(BlueprintType)
struct FAuraGameplayEffectContext : public FGameplayEffectContext
{
	GENERATED_BODY()
	
public:
#pragma region GettersAndSetters
	bool GetIsCriticalHit() const { return bIsCriticalHit; }
	bool GetIsBlockedHit() const { return bIsBlockedHit; }
	
	void SetIsCriticalHit(bool bInIsCriticalHit) { bIsCriticalHit = bInIsCriticalHit; }
	void SetIsBlockedHit(bool bInIsBlockedHit) { bIsBlockedHit = bInIsBlockedHit; }
#pragma endregion
	
#pragma region Overrides
	/** Returns the actual struct used for serialization, subclasses must override this! */
	virtual UScriptStruct* GetScriptStruct() const override
	{
		return StaticStruct();
	}
	
	/** Creates a copy of this context, used to duplicate for later modifications */
	virtual FAuraGameplayEffectContext* Duplicate() const override
	{
		FAuraGameplayEffectContext* NewContext = new FAuraGameplayEffectContext();
		*NewContext = *this;
		if (GetHitResult())
		{
			// Does a deep copy of the hit result
			NewContext->AddHitResult(*GetHitResult(), true);
		}
		return NewContext;
	}
	
	/** Custom serialization, subclasses must override this */
	virtual bool NetSerialize(FArchive& Ar, class UPackageMap* Map, bool& bOutSuccess) override;
#pragma endregion
	
protected:
#pragma region Properties
	UPROPERTY()
	bool bIsBlockedHit = false;
	
	UPROPERTY()
	bool bIsCriticalHit = false;
#pragma endregion
};

#pragma region TypeTraits
template<>
struct TStructOpsTypeTraits<FAuraGameplayEffectContext> : public TStructOpsTypeTraitsBase2<FAuraGameplayEffectContext>
{
	enum
	{
		WithNetSerializer = true,
		WithCopy = true // Necessary so that TSharedPtr<FHitResult> Data is copied around
	};
};
#pragma endregion
