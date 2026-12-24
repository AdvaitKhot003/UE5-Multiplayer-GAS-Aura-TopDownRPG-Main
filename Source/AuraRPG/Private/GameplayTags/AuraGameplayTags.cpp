// No Copyright.

#include "GameplayTags/AuraGameplayTags.h"

namespace AuraGameplayTags
{
#pragma region Tag Mappings
	const TMap<FGameplayTag, FGameplayTag>& GetDamageTypesToResistances()
	{
		static const TMap<FGameplayTag, FGameplayTag> DamageTypesToResistances = []()
		{
			TMap<FGameplayTag, FGameplayTag> Map;
			Map.Add(Damage_Fire, Attribute_Resistance_Fire);
			Map.Add(Damage_Lightning, Attribute_Resistance_Lightning);
			Map.Add(Damage_Arcane, Attribute_Resistance_Arcane);
			Map.Add(Damage_Physical, Attribute_Resistance_Physical);
			return Map;
		}();
		
		return DamageTypesToResistances;
	}
#pragma endregion
	
#pragma region Native Input Tags
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_Move, "Input.Move",
		"Binds directional movement input in PlayerController and cancels active auto-run");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_ShiftKey, "Input.ShiftKey",
		"Toggles bShiftKeyDown in PlayerController to force LMB into ability targeting instead of click-to-move");
#pragma endregion
	
#pragma region Ability Input Tags
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_RMB, "Input.RMB",
		"Routes Right Mouse Button press/hold/release events to matching ability specs in ASC");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_LMB, "Input.LMB",
		"Routes Left Mouse Button to ability activation when targeting, or click-to-move/auto-run otherwise");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_1Key, "Input.1Key",
		"Routes 1 key press/hold/release events to matching ability specs in ASC");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_2Key, "Input.2Key",
		"Routes 2 key press/hold/release events to matching ability specs in ASC");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_3Key, "Input.3Key",
		"Routes 3 key press/hold/release events to matching ability specs in ASC");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_4Key, "Input.4Key",
		"Routes 4 key press/hold/release events to matching ability specs in ASC");
#pragma endregion
	
#pragma region Character Class Tags
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Character_Class_Warrior, "Character.Class.Warrior",
		"Lookup key in CharacterClassInfoDataAsset to initialize Warrior default attributes and startup abilities");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Character_Class_Ranger, "Character.Class.Ranger",
		"Lookup key in CharacterClassInfoDataAsset to initialize Ranger default attributes and startup abilities");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Character_Class_Elementalist, "Character.Class.Elementalist",
		"Lookup key in CharacterClassInfoDataAsset to initialize Elementalist default attributes and startup abilities");
#pragma endregion
	
#pragma region Primary Attribute Tags
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attribute_Primary_Strength, "Attribute.Primary.Strength",
		"Maps to Strength attribute in TagsToAttributes and AttributeInfoDataAsset; scales physical damage");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attribute_Primary_Intelligence, "Attribute.Primary.Intelligence",
		"Maps to Intelligence attribute in TagsToAttributes and AttributeInfoDataAsset; scales magical damage");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attribute_Primary_Resilience, "Attribute.Primary.Resilience",
		"Maps to Resilience attribute in TagsToAttributes and AttributeInfoDataAsset; scales Armor and Armor Penetration");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attribute_Primary_Vigor, "Attribute.Primary.Vigor",
		"Maps to Vigor attribute in TagsToAttributes and AttributeInfoDataAsset; scales Max Health");
#pragma endregion
	
#pragma region Secondary Attribute Tags
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attribute_Secondary_Armor, "Attribute.Secondary.Armor",
		"Maps to Armor attribute; reduces incoming damage and contributes to Block Chance");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attribute_Secondary_ArmorPenetration, "Attribute.Secondary.ArmorPenetration",
		"Maps to ArmorPenetration attribute; ignores a percentage of target Armor and boosts Critical Hit Chance");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attribute_Secondary_BlockChance, "Attribute.Secondary.BlockChance",
		"Maps to BlockChance attribute; rolls chance to halve incoming damage");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attribute_Secondary_CriticalHitChance, "Attribute.Secondary.CriticalHitChance",
		"Maps to CriticalHitChance attribute; rolls chance to trigger a critical hit");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attribute_Secondary_CriticalHitDamage, "Attribute.Secondary.CriticalHitDamage",
		"Maps to CriticalHitDamage attribute; adds bonus damage when a critical hit occurs");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attribute_Secondary_CriticalHitResistance, "Attribute.Secondary.CriticalHitResistance",
		"Maps to CriticalHitResistance attribute; reduces attackers' effective Critical Hit Chance");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attribute_Secondary_HealthRegeneration, "Attribute.Secondary.HealthRegeneration",
		"Maps to HealthRegeneration attribute; drives periodic Health recovery per second");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attribute_Secondary_ManaRegeneration, "Attribute.Secondary.ManaRegeneration",
		"Maps to ManaRegeneration attribute; drives periodic Mana recovery per second");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attribute_Secondary_MaxHealth, "Attribute.Secondary.MaxHealth",
			"Maps to MaxHealth attribute; clamps Health and scales HUD health progress bar for player and enemies");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attribute_Secondary_MaxMana, "Attribute.Secondary.MaxMana",
		"Maps to MaxMana attribute; clamps Mana and scales HUD mana progress bar for player and enemies");
#pragma endregion
	
#pragma region Resistance Attribute Tags
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attribute_Resistance_Fire, "Attribute.Resistance.Fire",
		"Resistance attribute tag mapped from Damage.Fire to reduce incoming fire damage");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attribute_Resistance_Lightning, "Attribute.Resistance.Lightning",
		"Resistance attribute tag mapped from Damage.Lightning to reduce incoming lightning damage");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attribute_Resistance_Arcane, "Attribute.Resistance.Arcane",
		"Resistance attribute tag mapped from Damage.Arcane to reduce incoming arcane damage");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attribute_Resistance_Physical, "Attribute.Resistance.Physical",
		"Resistance attribute tag mapped from Damage.Physical to reduce incoming physical damage");
#pragma endregion
	
#pragma region Vital Attribute Tags
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attribute_Vital_Health, "Attribute.Vital.Health",
		"Maps to Health attribute; clamped between 0 and MaxHealth and triggers OutOfHealth at 0");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attribute_Vital_Mana, "Attribute.Vital.Mana",
		"Maps to Mana attribute; clamped between 0 and MaxMana and consumed by ability costs");
#pragma endregion
	
#pragma region Meta Attribute Tags
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attribute_Meta_IncomingDamage, "Attribute.Meta.IncomingDamage",
		"Server-only meta attribute consumed in PostGameplayEffectExecute to subtract Health and broadcast damage/death delegates");
#pragma endregion
	
#pragma region Damage Tags
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Damage_Fire, "Damage.Fire",
		"SetByCaller key on damage GameplayEffectSpecs to pass fire damage magnitude");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Damage_Lightning, "Damage.Lightning",
		"SetByCaller key on damage GameplayEffectSpecs to pass lightning damage magnitude");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Damage_Arcane, "Damage.Arcane",
		"SetByCaller key on damage GameplayEffectSpecs to pass arcane damage magnitude");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Damage_Physical, "Damage.Physical",
		"SetByCaller key on damage GameplayEffectSpecs to pass physical damage magnitude");
#pragma endregion
	
#pragma region Ability Tags
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_FireBolt, "Ability.FireBolt",
		"Identifies FireBolt ability spec for activation, cancellation, and blocking rules");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_HitReact, "Ability.HitReact",
		"Activates the shared HitReact ability via TryActivateAbilitiesByTag when OnDamageTaken fires");
#pragma endregion
	
#pragma region Effect Tags
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Effect_Ability_HitReact, "Effect.Ability.HitReact",
		"Granted to the target ASC while HitReact is active to zero movement speed and flag hit-reacting state");
#pragma endregion
	
#pragma region Event Tags
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Ability_FireBolt, "Event.Ability.FireBolt",
		"Dispatched by AnimNotify to wake WaitGameplayEvent in FireBoltAbility and spawn the projectile");
#pragma endregion
	
#pragma region Message Tags
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Message_Potion_Health, "Message.Potion.Health",
		"Applied as an AssetTag on Health Potion GameplayEffects to trigger the matching UI message row");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Message_Potion_Mana, "Message.Potion.Mana",
		"Applied as an AssetTag on Mana Potion GameplayEffects to trigger the matching UI message row");
#pragma endregion
}
