// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "Components/TimelineComponent.h"
#include "GameplayTagContainer.h"
#include "GameFramework/Character.h"
#include "Interface/CombatInterface.h"
#include "AuraCharacterBase.generated.h"

class UAbilitySystemComponent;
class UAttributeSet;
class UCurveFloat;
class UMaterialInstance;
class UMaterialInstanceDynamic;
class UMotionWarpingComponent;
class USkeletalMeshComponent;
struct FGameplayEffectSpec;

UCLASS(Abstract)
class AURARPG_API AAuraCharacterBase : public ACharacter, public IAbilitySystemInterface, public ICombatInterface
{
	GENERATED_BODY()
	
public:
	AAuraCharacterBase();
	
#pragma region Overrides
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
#pragma endregion
	
#pragma region Ability System Interface
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UAttributeSet* GetAttributeSet() const { return AttributeSet; }
#pragma endregion
	
#pragma region Combat Interface
	virtual FVector GetCombatWeaponSocketLocation() const override;
	virtual void SetMotionWarpTarget(const FVector& TargetLocation) override;
	virtual void ClearMotionWarpTarget() override;
	virtual UAnimMontage* GetHitReactMontage() const override;
#pragma endregion
	
protected:
#pragma region Components
	UPROPERTY(VisibleAnywhere, Category = "Aura|Combat")
	TObjectPtr<USkeletalMeshComponent> WeaponMesh;
	
	UPROPERTY(VisibleAnywhere, Category = "Aura|AbilitySystem")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	
	UPROPERTY(VisibleAnywhere, Category = "Aura|AbilitySystem")
	TObjectPtr<UAttributeSet> AttributeSet;
#pragma endregion
	
#pragma region Ability System Initialization
	virtual void InitAbilityCharacterInfo();
	virtual void InitDefaultAttributes(UAbilitySystemComponent* AbilitySystemComp);
	virtual void GrantStartupAbilities(UAbilitySystemComponent* AbilitySystemComp);
	void BindAttributeSetCallbacks();
#pragma endregion
	
#pragma region Combat & Death
	virtual void HandleDamageTaken(
		AActor* InstigatorActor, AActor* CauserActor, const FGameplayEffectSpec& EffectSpec, float DamageMagnitude);
	
	virtual void HandleOutOfHealth(
		AActor* InstigatorActor, AActor* CauserActor, const FGameplayEffectSpec& EffectSpec, float DamageMagnitude);
	
	virtual void Die();
	virtual void HandleDeath();
	
	UFUNCTION()
	void OnRep_Dead();
	
	UPROPERTY(ReplicatedUsing = OnRep_Dead)
	bool bDead = false;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Combat")
	float LifeSpan = 5.f;
	
	bool bDeathHandled = false;
	bool bIsHitReacting = false;
#pragma endregion
	
#pragma region Class Defaults
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Aura|ClassDefaults", meta = (Categories = "Character.Class"))
	FGameplayTag CharacterClassTag;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|ClassDefaults")
	float BaseWalkSpeed = 500.f;
#pragma endregion
	
private:
#pragma region Combat & Motion Warping
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Combat")
	FName WeaponTipSocketName;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|MotionWarping")
	FName WarpTargetName = FName("FacingTarget");
	
	UPROPERTY(VisibleAnywhere, Category = "Aura|MotionWarping")
	TObjectPtr<UMotionWarpingComponent> MotionWarpingComponent;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|HitReact")
	TObjectPtr<UAnimMontage> HitReactMontage;
#pragma endregion
	
#pragma region Dissolve
	void StartDissolve();
	UFUNCTION() void HandleDissolveUpdate(float DissolveValue);
	UFUNCTION() void HandleDissolveFinished();
	void ApplyDissolveToMesh(USkeletalMeshComponent* TargetMesh, UMaterialInstance* DissolveMI);
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Dissolve")
	TObjectPtr<UMaterialInstance> DissolveMaterialInstance;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Dissolve")
	TObjectPtr<UMaterialInstance> WeaponDissolveMaterialInstance;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Dissolve")
	TObjectPtr<UCurveFloat> DissolveCurve;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Dissolve")
	FName DissolveParameterName = FName("Dissolve");
	
	UPROPERTY()
	TArray<TObjectPtr<UMaterialInstanceDynamic>> DissolveDynamicMaterials;
	
	FTimeline DissolveTimeline;
#pragma endregion
	
#pragma region Damage FLoating Text
	void SendDamageNumber(AActor* InstigatorActor, const FGameplayEffectSpec& EffectSpec, float DamageMagnitude) const;
#pragma endregion
};
