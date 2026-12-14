// No Copyright.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "AuraHUD.generated.h"

class APlayerController;
class APlayerState;
class UAbilitySystemComponent;
class UAttributeMenuWidgetController;
class UAttributeSet;
class UOverlayWidget;
class UOverlayWidgetController;
struct FWidgetControllerParams;

UCLASS()
class AURARPG_API AAuraHUD : public AHUD
{
	GENERATED_BODY()
	
public:
#pragma region Overlay
	void InitOverlay(APlayerController* PC, APlayerState* PS, UAbilitySystemComponent* ASC, UAttributeSet* AS);
	UOverlayWidgetController* GetOverlayWidgetController(const FWidgetControllerParams& Params);
#pragma endregion
	
#pragma region Attribute Menu
	UAttributeMenuWidgetController* GetAttributeMenuWidgetController(const FWidgetControllerParams& Params);
#pragma endregion
	
private:
#pragma region Overlay
	UPROPERTY(EditDefaultsOnly, Category = "Aura|HUD")
	TSubclassOf<UOverlayWidget> OverlayWidgetClass;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|HUD")
	TSubclassOf<UOverlayWidgetController> OverlayWidgetControllerClass;
	
	UPROPERTY(Transient)
	TObjectPtr<UOverlayWidget> OverlayWidget;
	
	UPROPERTY(Transient)
	TObjectPtr<UOverlayWidgetController> OverlayWidgetController;
#pragma endregion
	
#pragma region Attribute Menu
	UPROPERTY(EditDefaultsOnly, Category = "Aura|HUD")
	TSubclassOf<UAttributeMenuWidgetController> AttributeMenuWidgetControllerClass;
	
	UPROPERTY(Transient)
	TObjectPtr<UAttributeMenuWidgetController> AttributeMenuWidgetController;
#pragma endregion
};
