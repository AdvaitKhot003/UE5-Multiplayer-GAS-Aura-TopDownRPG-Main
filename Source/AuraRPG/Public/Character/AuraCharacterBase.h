// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameplayTagContainer.h"
#include "GameFramework/Character.h"
#include "Interface/CombatInterface.h"
#include "AuraCharacterBase.generated.h"

class USkeletalMeshComponent;
class UAbilitySystemComponent;
class UAttributeSet;
class UGameplayEffect;
class UAuraGameplayAbility;
class UMotionWarpingComponent;
struct FGameplayEffectSpec;

UCLASS(Abstract)
class AURARPG_API AAuraCharacterBase : public ACharacter, public IAbilitySystemInterface, public ICombatInterface
{
	GENERATED_BODY()
	
public:
	AAuraCharacterBase();
	
#pragma region Ability System Interface
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UAttributeSet* GetAttributeSet() const { return nullptr; }
#pragma endregion
	
#pragma region Combat Interface
	virtual FVector GetCombatWeaponSocketLocation() const override;
	virtual void SetMotionWarpTarget(const FVector& TargetLocation) override;
	virtual void ClearMotionWarpTarget() override;
	virtual UAnimMontage* GetHitReactMontage() const override;
#pragma endregion
	
protected:
	UPROPERTY(VisibleAnywhere, Category = "Aura|Combat")
	TObjectPtr<USkeletalMeshComponent> WeaponMesh;
	
	UPROPERTY(VisibleAnywhere, Category = "Aura|AbilitySystem")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	
	UPROPERTY(VisibleAnywhere, Category = "Aura|AbilitySystem")
	TObjectPtr<UAttributeSet> AttributeSet;
	
	virtual void InitAbilityCharacterInfo();
	virtual void InitDefaultAttributes(UAbilitySystemComponent* SourceASC);
	
	void BindAttributeSetCallbacks();
	
	virtual void HandleDamageTaken(
		AActor* InstigatorActor, AActor* CauserActor, const FGameplayEffectSpec& EffectSpec, float DamageMagnitude);
	
	virtual void HandleOutOfHealth(AActor* InstigatorActor, AActor* CauserActor, const FGameplayEffectSpec& EffectSpec);
	
	bool bDead = false;
	
	void ApplyEffectSpecToSelf(UAbilitySystemComponent* SourceASC,
		const TSubclassOf<UGameplayEffect>& GameplayEffectClass, float Level = 1.f);
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Abilities")
	TArray<TSubclassOf<UAuraGameplayAbility>> StartupGameplayAbilities;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Aura|ClassDefaults", meta = (Categories = "Character.Class"))
	FGameplayTag CharacterClassTag;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|ClassDefaults")
	float BaseWalkSpeed = 500.f;
	
	bool bIsHitReacting = false;
	
private:
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Combat")
	FName WeaponTipSocketName;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|MotionWarping")
	FName WarpTargetName = FName("FacingTarget");
	
	UPROPERTY(VisibleAnywhere, Category = "Aura|MotionWarping")
	TObjectPtr<UMotionWarpingComponent> MotionWarpingComponent;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|HitReact")
	TObjectPtr<UAnimMontage> HitReactMontage;
};
