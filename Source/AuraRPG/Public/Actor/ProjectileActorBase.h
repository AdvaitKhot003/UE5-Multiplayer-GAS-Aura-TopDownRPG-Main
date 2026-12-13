// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayEffectTypes.h"
#include "ProjectileActorBase.generated.h"

class UAudioComponent;
class UNiagaraSystem;
class UProjectileMovementComponent;
class USoundBase;
class USphereComponent;

USTRUCT()
struct FProjectileImpactData
{
	GENERATED_BODY()

	UPROPERTY()
	bool bHit = false;

	UPROPERTY()
	FVector_NetQuantize ImpactLocation = FVector::ZeroVector;
};

UCLASS()
class AURARPG_API AProjectileActorBase : public AActor
{
	GENERATED_BODY()
	
public:
	AProjectileActorBase();
	
#pragma region Overrides
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PostInitializeComponents() override;
	
	// The local client already has a visual-only (local) copy of this projectile (bIsClient),
	// so don't replicate the server's copy to them. Everyone else still receives it.
	virtual bool IsNetRelevantFor(
		const AActor* RealViewer, const AActor* ViewTarget, const FVector& SrcLocation) const override;
	
	virtual void Destroyed() override;
#pragma endregion
	
#pragma region Projectile
	UPROPERTY(Transient)
	bool bIsClient = false;
	
	FGameplayEffectSpecHandle DamageEffectSpecHandle;
#pragma endregion
	
protected:
#pragma region Overrides
	virtual void BeginPlay() override;
#pragma endregion
	
private:
#pragma region Components
	UPROPERTY(VisibleAnywhere, Category = "Aura|Projectile")
	TObjectPtr<USphereComponent> SphereCollision;
	
	UPROPERTY(VisibleAnywhere, Category = "Aura|Projectile")
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;
#pragma endregion
	
#pragma region Collision
	UFUNCTION()
	void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION()
	void OnSphereHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent,
		FVector NormalImpulse, const FHitResult& Hit);
#pragma endregion
	
#pragma region Impact
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Projectile")
	float LifeSpan = 7.f;
	
	UPROPERTY(ReplicatedUsing = OnRep_ImpactData)
	FProjectileImpactData ImpactData;
	
	bool bImpactEffectsPlayed = false;
	
	void HandleImpact(const FVector& ImpactLocation);
	
	UFUNCTION()
	void OnRep_ImpactData();
#pragma endregion
	
#pragma region Damage
	bool IsValidTarget(AActor* OtherActor) const;
	void ApplyDamageEffect(AActor* TargetActor) const;
#pragma endregion
	
#pragma region Effects
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Projectile|FX")
	TObjectPtr<UNiagaraSystem> ImpactEffect;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Projectile|SFX")
	TObjectPtr<USoundBase> ImpactSound;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Projectile|SFX")
	TObjectPtr<USoundBase> LoopingSound;
	
	UPROPERTY(Transient)
	TObjectPtr<UAudioComponent> LoopingSoundComponent;
	
	void PlayImpactEffects(const FVector& Location);
	void StopLoopingSound();
#pragma endregion
};
