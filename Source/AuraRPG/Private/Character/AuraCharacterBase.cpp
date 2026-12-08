// No Copyright.

#include "Character/AuraCharacterBase.h"
#include "Components/CapsuleComponent.h"
#include "AbilitySystemComponent.h"
#include "MotionWarpingComponent.h"
#include "AuraRPG/AuraRPG.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Curves/CurveFloat.h"
#include "TimerManager.h"
#include "GameplayTags/AuraGameplayTags.h"

AAuraCharacterBase::AAuraCharacterBase()
{
	PrimaryActorTick.bCanEverTick = false;
	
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
	check(HitReactMontage);
	return HitReactMontage;
}

void AAuraCharacterBase::InitAbilityCharacterInfo()
{
	
}

UAbilitySystemComponent* AAuraCharacterBase::GetAbilitySystemComponent() const
{
	return nullptr;
}

void AAuraCharacterBase::InitDefaultAttributes(UAbilitySystemComponent* SourceASC)
{
	
}

void AAuraCharacterBase::BindAttributeSetCallbacks()
{
	if (!HasAuthority()) return;
	
	const UAttributeSet* AS = GetAttributeSet();
	if (!AS) return;
	
	if (const UAuraAttributeSet* AuraAttributeSet = Cast<UAuraAttributeSet>(AS))
	{
		AuraAttributeSet->OnDamageTaken.AddUObject(this, &ThisClass::HandleDamageTaken);
		AuraAttributeSet->OnOutOfHealth.AddUObject(this, &ThisClass::HandleOutOfHealth);
	}
}

void AAuraCharacterBase::HandleDamageTaken(
	AActor* InstigatorActor, AActor* CauserActor, const FGameplayEffectSpec& EffectSpec, float DamageMagnitude)
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC || bDead) return;
	
	const FGameplayTagContainer TagContainer(AuraGameplayTags::Ability_HitReact);
	ASC->TryActivateAbilitiesByTag(TagContainer);
}

void AAuraCharacterBase::HandleOutOfHealth(
	AActor* InstigatorActor, AActor* CauserActor, const FGameplayEffectSpec& EffectSpec)
{
	if (bDead) return;
	bDead = true;
	
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		ASC->CancelAllAbilities();
	}
	
	Die();
}

void AAuraCharacterBase::Die()
{
	MulticastHandleDeath();
}

void AAuraCharacterBase::MulticastHandleDeath_Implementation()
{
	bDead = true;
	
	if (WeaponMesh)
	{
		WeaponMesh->DetachFromComponent(FDetachmentTransformRules(EDetachmentRule::KeepWorld, true));
		WeaponMesh->SetLinearDamping(1.5f);
		WeaponMesh->SetAngularDamping(3.0f);
		WeaponMesh->SetSimulatePhysics(true);
		WeaponMesh->SetEnableGravity(true);
		WeaponMesh->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
		WeaponMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
		WeaponMesh->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	}
	
	if (USkeletalMeshComponent* CharacterMesh = GetMesh())
	{
		CharacterMesh->SetSimulatePhysics(true);
		CharacterMesh->SetEnableGravity(true);
		CharacterMesh->SetGenerateOverlapEvents(false);
		CharacterMesh->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
		CharacterMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
		CharacterMesh->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	}
	
	if (UCapsuleComponent* Capsule = GetCapsuleComponent())
	{
		Capsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	
	StartDissolve();
}

void AAuraCharacterBase::StartDissolve()
{
	if (GetNetMode() == NM_DedicatedServer || !DissolveCurve) return;
	
	ApplyDissolveToMesh(GetMesh(), DissolveMaterialInstance);
	ApplyDissolveToMesh(WeaponMesh, WeaponDissolveMaterialInstance);
	
	if (DissolveDynamicMaterials.IsEmpty()) return;
	
	float MinTime = 0.f;
	DissolveCurve->GetTimeRange(MinTime, DissolveDuration);
	DissolveElapsedTime = 0.f;
	
	const float InitialDissolveValue = DissolveCurve->GetFloatValue(0.f);
	for (UMaterialInstanceDynamic* DynamicMaterial : DissolveDynamicMaterials)
	{
		if (DynamicMaterial)
		{
			DynamicMaterial->SetScalarParameterValue(DissolveParameterName, InitialDissolveValue);
		}
	}
	
	GetWorldTimerManager().SetTimer(
		DissolveTimerHandle, this, &ThisClass::UpdateDissolve, DissolveUpdateInterval, true);
}

void AAuraCharacterBase::UpdateDissolve()
{
	DissolveElapsedTime += DissolveUpdateInterval;
	
	const float ClampedTime = FMath::Min(DissolveElapsedTime, DissolveDuration);
	const float DissolveValue = DissolveCurve->GetFloatValue(ClampedTime);
	
	for (UMaterialInstanceDynamic* DynamicMaterial : DissolveDynamicMaterials)
	{
		if (DynamicMaterial)
		{
			DynamicMaterial->SetScalarParameterValue(DissolveParameterName, DissolveValue);
		}
	}
	
	if (DissolveElapsedTime >= DissolveDuration)
	{
		GetWorldTimerManager().ClearTimer(DissolveTimerHandle);
	}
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

void AAuraCharacterBase::ApplyEffectSpecToSelf(UAbilitySystemComponent* SourceASC,
	const TSubclassOf<UGameplayEffect>& GameplayEffectClass, float Level)
{
	if (!HasAuthority() || !SourceASC || !GameplayEffectClass) return;
	
	FGameplayEffectContextHandle EffectContextHandle = SourceASC->MakeEffectContext();
	EffectContextHandle.AddSourceObject(this);
	
	const FGameplayEffectSpecHandle EffectSpecHandle =
		SourceASC->MakeOutgoingSpec(GameplayEffectClass, Level, EffectContextHandle);
	if (!EffectSpecHandle.IsValid()) return;
	
	SourceASC->ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data.Get());
}
