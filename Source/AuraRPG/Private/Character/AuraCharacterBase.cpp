// No Copyright.

#include "Character/AuraCharacterBase.h"
#include "Components/CapsuleComponent.h"
#include "AbilitySystemComponent.h"
#include "MotionWarpingComponent.h"
#include "AuraRPG/AuraRPG.h"
#include "GameFramework/CharacterMovementComponent.h"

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
