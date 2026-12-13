// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "GameplayTagContainer.h"
#include "AnimNotify_SendGameplayEvent.generated.h"

UCLASS()
class AURARPG_API UAnimNotify_SendGameplayEvent : public UAnimNotify
{
	GENERATED_BODY()
	
public:
#pragma region Overrides
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
		const FAnimNotifyEventReference& EventReference) override;
#pragma endregion
	
private:
#pragma region Event
	UPROPERTY(EditAnywhere, Category = "Aura|Event")
	FGameplayTag EventTag;
#pragma endregion
};
