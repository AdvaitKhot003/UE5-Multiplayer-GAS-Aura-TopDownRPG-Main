// No Copyright.

#include "Actor/ProjectileActorBase.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Components/AudioComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "NiagaraFunctionLibrary.h"

#include "AuraRPG/AuraRPG.h"

AProjectileActorBase::AProjectileActorBase()
{
	bReplicates = true;
	SetReplicatingMovement(true);
	
	PrimaryActorTick.bCanEverTick = false;
	
	SphereCollision = CreateDefaultSubobject<USphereComponent>("SphereComp");
	SetRootComponent(SphereCollision);
	
	SphereCollision->SetSphereRadius(50.f);
	SphereCollision->SetGenerateOverlapEvents(true);
	SphereCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	SphereCollision->SetCollisionObjectType(ECC_Projectile);
	
	FCollisionResponseContainer CollisionResponses;
	CollisionResponses.SetAllChannels(ECR_Ignore);
	CollisionResponses.SetResponse(ECC_WorldStatic, ECR_Block);
	CollisionResponses.SetResponse(ECC_WorldDynamic, ECR_Overlap);
	CollisionResponses.SetResponse(ECC_Pawn, ECR_Overlap);
	SphereCollision->SetCollisionResponseToChannels(CollisionResponses);
	
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>("ProjectileMovementComp");
	ProjectileMovement->InitialSpeed = 500.f;
	ProjectileMovement->MaxSpeed = 500.f;
	ProjectileMovement->ProjectileGravityScale = 0.f;
}

#pragma region Overrides
void AProjectileActorBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(AProjectileActorBase, ImpactData);
}

void AProjectileActorBase::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	
	// Bind before FinishSpawning runs initial overlap checks so point-blank hits aren't missed.
	SphereCollision->OnComponentBeginOverlap.AddDynamic(this, &ThisClass::OnSphereOverlap);
	SphereCollision->OnComponentHit.AddDynamic(this, &ThisClass::OnSphereHit);
}

bool AProjectileActorBase::IsNetRelevantFor(
	const AActor* RealViewer, const AActor* ViewTarget, const FVector& SrcLocation) const
{
	if (RealViewer && IsOwnedBy(RealViewer)) return false;
	
	return Super::IsNetRelevantFor(RealViewer, ViewTarget, SrcLocation);
}

void AProjectileActorBase::Destroyed()
{
	if (!bImpactEffectsPlayed && ImpactData.bHit)
	{
		PlayImpactEffects(ImpactData.ImpactLocation);
	}
	
	StopLoopingSound();
	Super::Destroyed();
}

void AProjectileActorBase::BeginPlay()
{
	Super::BeginPlay();
	
	// A point-blank overlap during FinishSpawning may have already triggered HandleImpact.
	if (ImpactData.bHit) return;
	
	if (HasAuthority())
	{
		SetLifeSpan(LifeSpan);
	}
	
	if (AActor* InstigatorActor = GetInstigator())
	{
		SphereCollision->IgnoreActorWhenMoving(InstigatorActor, true);
	}
	
	if (!IsNetMode(NM_DedicatedServer) && LoopingSound)
	{
		LoopingSoundComponent = UGameplayStatics::SpawnSoundAttached(
			LoopingSound,
			GetRootComponent(),
			NAME_None,
			FVector::ZeroVector,
			EAttachLocation::KeepRelativeOffset,
			true
		);
	}
}
#pragma endregion

#pragma region Collision
void AProjectileActorBase::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!HasAuthority() || ImpactData.bHit) return;
	
	// Runs on BOTH Server and local predicted client (bIsClient) so cosmetic projectiles
	// pass through triggers, allies, and non-ASC objects identically to the server.
	if (!IsValidTarget(OtherActor)) return;
	
	if (!bIsClient)
	{
		ApplyDamageEffect(OtherActor);
	}
	
	const FVector HitLocation =
		bFromSweep && !SweepResult.ImpactPoint.IsZero() ? FVector(SweepResult.ImpactPoint) : GetActorLocation();
	HandleImpact(HitLocation);
}

void AProjectileActorBase::OnSphereHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit)
{
	if (!HasAuthority() || ImpactData.bHit || !OtherActor || OtherActor == GetInstigator()) return;
	
	const FVector HitLocation = !Hit.ImpactPoint.IsZero() ? FVector(Hit.ImpactPoint) : GetActorLocation();
	HandleImpact(HitLocation);
}
#pragma endregion

#pragma region Impact
void AProjectileActorBase::HandleImpact(const FVector& ImpactLocation)
{
	ImpactData.bHit = true;
	ImpactData.ImpactLocation = ImpactLocation;
	
	PlayImpactEffects(ImpactLocation);
	StopLoopingSound();
	
	if (bIsClient)
	{
		// Local predicted copy has no remote proxies waiting on replication.
		Destroy();
		return;
	}
	
	// Hide, freeze, and flush ImpactData immediately so remote clients receive it before destruction.
	SphereCollision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	ProjectileMovement->StopMovementImmediately();
	SetActorHiddenInGame(true);
	ForceNetUpdate();
	SetLifeSpan(0.5f);
}

void AProjectileActorBase::OnRep_ImpactData()
{
	if (!ImpactData.bHit) return;
	
	PlayImpactEffects(ImpactData.ImpactLocation);
	StopLoopingSound();
	ProjectileMovement->StopMovementImmediately();
	SetActorHiddenInGame(true);
}
#pragma endregion

#pragma region Damage
bool AProjectileActorBase::IsValidTarget(AActor* OtherActor) const
{
	if (!OtherActor || OtherActor == GetInstigator()) return false;
	
	// Filter out non-combat actors (trigger volumes, destructible props without an ASC, etc.)
	// Note: GetAbilitySystemComponent works on both Server and Clients for replicated Actors/PlayerStates.
	const UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OtherActor);
	if (!TargetASC) return false;
	
	// Add your team / friendly-fire check here when factions or GameplayTags are set up, e.g.:
	// if (UAuraAbilitySystemLibrary::IsNotFriend(GetInstigator(), OtherActor)) return false;
	return true;
}

void AProjectileActorBase::ApplyDamageEffect(AActor* TargetActor) const
{
	if (!DamageEffectSpecHandle.IsValid()) return;
	
	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);
	if (!TargetASC) return;
	TargetASC->ApplyGameplayEffectSpecToSelf(*DamageEffectSpecHandle.Data.Get());
}
#pragma endregion

#pragma region Effects
void AProjectileActorBase::PlayImpactEffects(const FVector& Location)
{
	if (bImpactEffectsPlayed || IsNetMode(NM_DedicatedServer)) return;
	bImpactEffectsPlayed = true;
	
	if (ImpactEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ImpactEffect, Location);
	}
	
	if (ImpactSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, ImpactSound, Location);
	}
}

void AProjectileActorBase::StopLoopingSound()
{
	if (IsValid(LoopingSoundComponent))
	{
		LoopingSoundComponent->Stop();
		LoopingSoundComponent = nullptr;
	}
}
#pragma endregion
