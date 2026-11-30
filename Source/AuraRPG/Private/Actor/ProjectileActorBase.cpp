// No Copyright.

#include "Actor/ProjectileActorBase.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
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

void AProjectileActorBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(AProjectileActorBase, ImpactData);
}

void AProjectileActorBase::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	
	// Bind before FinishSpawning runs initial overlap checks so point-blank hits aren't missed.
	SphereCollision->OnComponentBeginOverlap.AddDynamic(this, &AProjectileActorBase::OnSphereOverlap);
	SphereCollision->OnComponentHit.AddDynamic(this, &AProjectileActorBase::OnSphereHit);
}

bool AProjectileActorBase::IsNetRelevantFor(
	const AActor* RealViewer, const AActor* ViewTarget, const FVector& SrcLocation) const
{
	// Walks the full Owner chain (Projectile -> PlayerState/Pawn -> PlayerController)
	// before Super::IsNetRelevantFor returns true for owned actors.
	if (RealViewer && IsOwnedBy(RealViewer))
	{
		return false;
	}
	return Super::IsNetRelevantFor(RealViewer, ViewTarget, SrcLocation);
}

void AProjectileActorBase::BeginPlay()
{
	Super::BeginPlay();
	
	// Only authoritative instances (server copy + local bIsClient copy) manage their own lifespan.
	// Remote proxies stay alive until the server destroys them.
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
			true); // bStopWhenAttachedToDestroyed
	}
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

void AProjectileActorBase::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!HasAuthority() || ImpactData.bHit || !OtherActor || OtherActor == GetInstigator()) return;
	
	// TODO: Validate target (e.g., team/friendly-fire check, ASC presence) before applying GE and impacting.
	if (!bIsClient)
	{
		// Apply the GameplayEffectSpec to the target ASC
	}
	
	const FVector HitLocation = (bFromSweep && !SweepResult.ImpactPoint.IsZero())
		? FVector(SweepResult.ImpactPoint)
		: GetActorLocation();

	HandleImpact(HitLocation);
}

void AProjectileActorBase::OnSphereHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit)
{
	if (!HasAuthority() || ImpactData.bHit || !OtherActor || OtherActor == GetInstigator()) return;
	
	const FVector HitLocation = !Hit.ImpactPoint.IsZero() ? FVector(Hit.ImpactPoint) : GetActorLocation();
	HandleImpact(HitLocation);
}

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
	SetLifeSpan(0.2f);
}

void AProjectileActorBase::OnRep_ImpactData()
{
	if (!ImpactData.bHit) return;
	
	PlayImpactEffects(ImpactData.ImpactLocation);
	StopLoopingSound();
	ProjectileMovement->StopMovementImmediately();
	SetActorHiddenInGame(true);
}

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
