// No Copyright.

#include "Character/AuraCharacterBase.h"

#include "AbilitySystemComponent.h"
#include "Components/CapsuleComponent.h"
#include "Curves/CurveFloat.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerState.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "MotionWarpingComponent.h"
#include "Net/UnrealNetwork.h"

#include "AbilitySystem/AuraAbilitySystemLibrary.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "AuraRPG/AuraRPG.h"
#include "GameplayTags/AuraGameplayTags.h"
#include "Player/AuraPlayerController.h"
#include "Types/AuraAbilityTypes.h"

AAuraCharacterBase::AAuraCharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;
	
	GetCapsuleComponent()->InitCapsuleSize(34.f, 84.f);
	GetCapsuleComponent()->SetGenerateOverlapEvents(false);
	
	GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
	GetMesh()->SetGenerateOverlapEvents(true);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	GetMesh()->SetCollisionObjectType(ECC_Pawn);
	GetMesh()->SetCollisionResponseToChannel(ECC_Projectile, ECR_Overlap);
	
	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>("SkeletalMeshComp");
	WeaponMesh->SetupAttachment(GetMesh(), FName("WeaponHandSocket"));
	WeaponMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	MotionWarpingComponent = CreateDefaultSubobject<UMotionWarpingComponent>("MotionWarpingComp");
}

#pragma region Overrides
void AAuraCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
	if (!bDead) return;
	HandleDeath();
}

void AAuraCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	DissolveTimeline.TickTimeline(DeltaTime);
}

void AAuraCharacterBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(AAuraCharacterBase, bDead);
}
#pragma endregion

#pragma region Ability System Interface
UAbilitySystemComponent* AAuraCharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}
#pragma endregion

#pragma region Combat Interface
FVector AAuraCharacterBase::GetCombatWeaponSocketLocation() const
{
	if (!WeaponMesh) return FVector::ZeroVector;
	return WeaponMesh->GetSocketLocation(WeaponTipSocketName);
}

void AAuraCharacterBase::SetMotionWarpTarget(const FVector& TargetLocation)
{
	if (!MotionWarpingComponent) return;
	MotionWarpingComponent->AddOrUpdateWarpTargetFromLocation(WarpTargetName, TargetLocation);
}

void AAuraCharacterBase::ClearMotionWarpTarget()
{
	if (!MotionWarpingComponent) return;
	MotionWarpingComponent->RemoveWarpTarget(WarpTargetName);
}

UAnimMontage* AAuraCharacterBase::GetHitReactMontage() const
{
	if (!HitReactMontage) return nullptr;
	return HitReactMontage;
}
#pragma endregion

#pragma region Ability System Initialization
void AAuraCharacterBase::InitAbilityCharacterInfo()
{
	
}

void AAuraCharacterBase::InitDefaultAttributes(UAbilitySystemComponent* AbilitySystemComp)
{
	
}

void AAuraCharacterBase::GrantStartupAbilities(UAbilitySystemComponent* AbilitySystemComp)
{
	
}

void AAuraCharacterBase::BindAttributeSetCallbacks()
{
	if (!HasAuthority()) return;
	
	const UAttributeSet* DefaultAttributeSet = GetAttributeSet();
	if (!DefaultAttributeSet) return;
	
	if (const UAuraAttributeSet* AuraAttributeSet = Cast<UAuraAttributeSet>(DefaultAttributeSet))
	{
		if (!AuraAttributeSet->OnDamageTaken.IsBoundToObject(this))
		{
			AuraAttributeSet->OnDamageTaken.AddUObject(this, &ThisClass::HandleDamageTaken);
		}
		if (!AuraAttributeSet->OnOutOfHealth.IsBoundToObject(this))
		{
			AuraAttributeSet->OnOutOfHealth.AddUObject(this, &ThisClass::HandleOutOfHealth);
		}
	}
}
#pragma endregion

#pragma region Combat & Death
void AAuraCharacterBase::HandleDamageTaken(
	AActor* InstigatorActor, AActor* CauserActor, const FGameplayEffectSpec& EffectSpec, float DamageMagnitude)
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC || bDead) return;
	
	if (DamageMagnitude > 0.f)
	{
		SendDamageNumber(InstigatorActor, EffectSpec, DamageMagnitude);
	}
	
	const FGameplayTagContainer TagContainer(AuraGameplayTags::Ability_HitReact);
	ASC->TryActivateAbilitiesByTag(TagContainer);
}

void AAuraCharacterBase::HandleOutOfHealth(
	AActor* InstigatorActor, AActor* CauserActor, const FGameplayEffectSpec& EffectSpec, float DamageMagnitude)
{
	if (bDead) return;
	bDead = true;
	
	if (DamageMagnitude > 0.f)
	{
		SendDamageNumber(InstigatorActor, EffectSpec, DamageMagnitude);
	}
	
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		ASC->CancelAllAbilities();
	}
	
	Die();
}

void AAuraCharacterBase::Die()
{
	bDead = true;
	HandleDeath();
	ForceNetUpdate();
}

void AAuraCharacterBase::OnRep_Dead()
{
	if (!bDead || !HasActorBegunPlay()) return;
	HandleDeath();
}

void AAuraCharacterBase::HandleDeath()
{
	if (bDeathHandled) return;
	bDeathHandled = true;
	
	if (UCharacterMovementComponent* MovementComponent = GetCharacterMovement())
	{
		MovementComponent->StopMovementImmediately();
		MovementComponent->DisableMovement();
	}
	
	if (WeaponMesh)
	{
		WeaponMesh->DetachFromComponent(FDetachmentTransformRules(EDetachmentRule::KeepWorld, true));
		WeaponMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
		WeaponMesh->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
		WeaponMesh->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
		WeaponMesh->SetLinearDamping(1.5f);
		WeaponMesh->SetAngularDamping(3.0f);
		WeaponMesh->SetMaxDepenetrationVelocity(NAME_None, 100.f);
		WeaponMesh->SetAllUseCCD(true);
		WeaponMesh->SetEnableGravity(true);
		WeaponMesh->SetSimulatePhysics(true);
	}
	
	if (USkeletalMeshComponent* CharacterMesh = GetMesh())
	{
		CharacterMesh->SetGenerateOverlapEvents(false);
		CharacterMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
		CharacterMesh->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
		CharacterMesh->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
		CharacterMesh->SetEnableGravity(true);
		CharacterMesh->SetSimulatePhysics(true);
	}
	
	if (UCapsuleComponent* Capsule = GetCapsuleComponent())
	{
		Capsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	
	StartDissolve();
}
#pragma endregion

#pragma region Dissolve
void AAuraCharacterBase::StartDissolve()
{
	if (GetNetMode() == NM_DedicatedServer || !DissolveCurve) return;
	
	DissolveDynamicMaterials.Empty();
	ApplyDissolveToMesh(GetMesh(), DissolveMaterialInstance);
	ApplyDissolveToMesh(WeaponMesh, WeaponDissolveMaterialInstance);
	
	if (DissolveDynamicMaterials.IsEmpty()) return;
	
	FOnTimelineFloat UpdateDelegate;
	UpdateDelegate.BindUFunction(this, FName("HandleDissolveUpdate"));
	
	FOnTimelineEvent FinishedDelegate;
	FinishedDelegate.BindUFunction(this, FName("HandleDissolveFinished"));
	
	DissolveTimeline = FTimeline();
	DissolveTimeline.AddInterpFloat(DissolveCurve, UpdateDelegate);
	DissolveTimeline.SetTimelineFinishedFunc(FinishedDelegate);
	DissolveTimeline.SetTimelineLengthMode(TL_LastKeyFrame);
	DissolveTimeline.SetLooping(false);
	
	SetActorTickEnabled(true);
	DissolveTimeline.PlayFromStart();
}

void AAuraCharacterBase::ApplyDissolveToMesh(USkeletalMeshComponent* TargetMesh, UMaterialInstance* DissolveMI)
{
	if (!TargetMesh || !DissolveMI) return;
	
	const int32 NumMaterials = TargetMesh->GetNumMaterials();
	for (int32 Index = 0; Index < NumMaterials; ++Index)
	{
		UMaterialInstanceDynamic* DynamicMaterial = UMaterialInstanceDynamic::Create(DissolveMI, this);
		TargetMesh->SetMaterial(Index, DynamicMaterial);
		DissolveDynamicMaterials.Add(DynamicMaterial);
	}
}

void AAuraCharacterBase::HandleDissolveUpdate(float DissolveValue)
{
	for (UMaterialInstanceDynamic* DynamicMaterial : DissolveDynamicMaterials)
	{
		if (!DynamicMaterial) continue;
		DynamicMaterial->SetScalarParameterValue(DissolveParameterName, DissolveValue);
	}
}

void AAuraCharacterBase::HandleDissolveFinished()
{
	SetActorTickEnabled(false);
}
#pragma endregion

#pragma region Floating Damage Text
namespace
{
	AAuraPlayerController* ResolvePlayerController(AActor* Actor)
	{
		if (!Actor) return nullptr;
		
		if (const APlayerState* PlayerState = Cast<APlayerState>(Actor))
		{
			return Cast<AAuraPlayerController>(PlayerState->GetPlayerController());
		}
		
		if (const APawn* ControlledPawn = Cast<APawn>(Actor))
		{
			return Cast<AAuraPlayerController>(ControlledPawn->GetController());
		}
		
		return nullptr;
	}
}

void AAuraCharacterBase::SendDamageNumber(
	AActor* InstigatorActor, const FGameplayEffectSpec& EffectSpec, float DamageMagnitude) const
{
	if (DamageMagnitude <= 0.f) return;
	
	AAuraPlayerController* TargetPlayerController = ResolvePlayerController(InstigatorActor);
	if (!TargetPlayerController)
	{
		TargetPlayerController = Cast<AAuraPlayerController>(GetController());
	}
	if (!TargetPlayerController) return;
	
	FVector SpawnLocation = GetActorLocation();
	if (const UCapsuleComponent* Capsule = GetCapsuleComponent())
	{
		SpawnLocation.Z += Capsule->GetScaledCapsuleHalfHeight();
	}
	
	const FGameplayEffectContextHandle& EffectContextHandle = EffectSpec.GetContext();
	
	FDamageTextData DamageTextData;
	DamageTextData.DamageMagnitude = DamageMagnitude;
	DamageTextData.SpawnLocation = SpawnLocation;
	DamageTextData.bBlockedHit = UAuraAbilitySystemLibrary::GetIsBlockedHit(EffectContextHandle);
	DamageTextData.bCriticalHit = UAuraAbilitySystemLibrary::GetIsCriticalHit(EffectContextHandle);
	
	TargetPlayerController->ClientShowDamageNumber(DamageTextData);
}
#pragma endregion
