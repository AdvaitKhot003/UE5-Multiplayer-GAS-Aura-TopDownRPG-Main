// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectTypes.h"
#include "GameFramework/Actor.h"
#include "ProjectileActorBase.generated.h"

class USphereComponent;
class UProjectileMovementComponent;
class USoundBase;
class UAudioComponent;
class UNiagaraSystem;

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
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PostInitializeComponents() override;
	
	// The local client already has a visual-only (local) copy of this projectile (bIsClient),
	// so don't replicate the server's copy to them. Everyone else still receives it.
	virtual bool IsNetRelevantFor(
		const AActor* RealViewer, const AActor* ViewTarget, const FVector& SrcLocation) const override;
	
	virtual void Destroyed() override;
	
	UPROPERTY(Transient)
	bool bIsClient = false;
	
	FGameplayEffectSpecHandle DamageEffectSpecHandle;
	
protected:
	virtual void BeginPlay() override;
	
private:
	UFUNCTION()
	void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION()
	void OnSphereHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent,
		FVector NormalImpulse, const FHitResult& Hit);
	
	void HandleImpact(const FVector& ImpactLocation);
	void PlayImpactEffects(const FVector& Location);
	void StopLoopingSound();
	
	UPROPERTY(VisibleAnywhere, Category = "Aura|Projectile")
	TObjectPtr<USphereComponent> SphereCollision;
	
	UPROPERTY(VisibleAnywhere, Category = "Aura|Projectile")
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Projectile")
	float LifeSpan = 7.f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Projectile|FX")
	TObjectPtr<UNiagaraSystem> ImpactEffect;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Projectile|SFX")
	TObjectPtr<USoundBase> ImpactSound;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Projectile|SFX")
	TObjectPtr<USoundBase> LoopingSound;
	
	UPROPERTY(Transient)
	TObjectPtr<UAudioComponent> LoopingSoundComponent;
	
	UPROPERTY(ReplicatedUsing = OnRep_ImpactData)
	FProjectileImpactData ImpactData;
	
	UFUNCTION()
	void OnRep_ImpactData();
	
	bool IsValidTarget(AActor* OtherActor) const;
	void ApplyDamageEffect(AActor* TargetActor) const;
	
	bool bImpactEffectsPlayed = false;
};
