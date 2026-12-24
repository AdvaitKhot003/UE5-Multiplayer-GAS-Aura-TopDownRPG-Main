// No Copyright.

#pragma once

#include "NativeGameplayTags.h"

namespace AuraGameplayTags
{
#pragma region Tag Mappings
	AURARPG_API const TMap<FGameplayTag, FGameplayTag>& GetDamageTypesToResistances();
#pragma endregion
	
#pragma region Native Input Tags
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_Move);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_ShiftKey);
#pragma endregion
	
#pragma region Ability Input Tags
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_RMB);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_LMB);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_1Key);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_2Key);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_3Key);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_4Key);
#pragma endregion
	
#pragma region Character Class Tags
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Character_Class_Warrior);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Character_Class_Ranger);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Character_Class_Elementalist);
#pragma endregion
	
#pragma region Primary Attribute Tags
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Primary_Strength);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Primary_Intelligence);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Primary_Resilience);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Primary_Vigor);
#pragma endregion
	
#pragma region Secondary Attribute Tags
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Secondary_Armor);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Secondary_ArmorPenetration);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Secondary_BlockChance);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Secondary_CriticalHitChance);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Secondary_CriticalHitDamage);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Secondary_CriticalHitResistance);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Secondary_HealthRegeneration);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Secondary_ManaRegeneration);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Secondary_MaxHealth);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Secondary_MaxMana);
#pragma endregion
	
#pragma region Resistance Attribute Tags
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Resistance_Fire);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Resistance_Lightning);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Resistance_Arcane);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Resistance_Physical);
#pragma endregion
	
#pragma region Vital Attribute Tags
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Vital_Health);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Vital_Mana);
#pragma endregion
	
#pragma region Meta Attribute Tags
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_Meta_IncomingDamage);
#pragma endregion
	
#pragma region Damage Tags
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Fire);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Lightning);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Arcane);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Physical);
#pragma endregion
	
#pragma region Ability Tags
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_FireBolt);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_HitReact);
#pragma endregion
	
#pragma region Effect Tags
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Effect_Ability_HitReact);
#pragma endregion
	
#pragma region Event Tags
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Ability_FireBolt);
#pragma endregion
	
#pragma region Message Tags
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Message_Potion_Health);
	AURARPG_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Message_Potion_Mana);
#pragma endregion
}
