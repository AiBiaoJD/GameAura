// Copyright ABiao


#include "My_AuraGamePlayTags_Singleton.h"

#include "GameplayTagsManager.h"


FMy_AuraGameplayTags FMy_AuraGameplayTags::GameplayTagsInstance; //C++：定义，才分配内存，不能省


void FMy_AuraGameplayTags::InitializeNativeGameplayTags()
{
	/*
	 * Primary Attribute Tag
	 */
	// Strength: Increases physical damage.
	GameplayTagsInstance.My_Attribute_Primary_Strength = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_Attribute.Primary.Strength"), FString("Increases physical damage."));

	// Intelligence: Increases magical damage.
	GameplayTagsInstance.My_Attribute_Primary_Intelligence = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_Attribute.Primary.Intelligence"), FString("Increases magical damage."));

	// Resilience: Increases defense and reduces damage taken.
	GameplayTagsInstance.My_Attribute_Primary_Resilience = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_Attribute.Primary.Resilience"), FString("Increases defense and reduces damage taken."));

	// Vigor: Increases health and related attributes.
	GameplayTagsInstance.My_Attribute_Primary_VIgor = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_Attribute.Primary.VIgor"), FString("Increases health and related attributes."));


	/*
	 * SecondaryAttribute Tag
	 */
	// Armor: Reduces damage taken by a percentage and increases Block Chance (halves damage taken) and reduces critical damage from enemies.
	GameplayTagsInstance.My_Attribute_Secondary_Armor = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_Attribute.Secondary.Armor"), FString("Reduces damage taken by a percentage and increases Block Chance (halves damage taken) and reduces critical damage from enemies."));

	// Armor Penetration: Ignores a portion of the enemy's armor and increases critical hit chance.
	GameplayTagsInstance.My_Attribute_Secondary_ArmorPenetration = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_Attribute.Secondary.ArmorPenetration"), FString("Ignores a portion of the enemy's armor and increases critical hit chance."));

	// Health Regeneration: Automatically regenerates health per second.
	GameplayTagsInstance.My_Attribute_Secondary_HealthRegeneration = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_Attribute.Secondary.HealthRegeneration"), FString("Automatically regenerates health per second."));

	// Mana Regeneration: Automatically regenerates mana per second.
	GameplayTagsInstance.My_Attribute_Secondary_ManaRegeneration = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_Attribute.Secondary.ManaRegeneration"), FString("Automatically regenerates mana per second."));

	// Max Health: Maximum health value, controlled by Vigor.
	GameplayTagsInstance.My_Attribute_Secondary_MaxHealth = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_Attribute.Secondary.MaxHealth"), FString("Maximum health value, controlled by Vigor."));

	// Max Mana: Maximum mana value, controlled by Intelligence.
	GameplayTagsInstance.My_Attribute_Secondary_MaxMana = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_Attribute.Secondary.MaxMana"), FString("Maximum mana value, controlled by Intelligence."));

	// Block Chance: Chance to halve incoming damage.
	GameplayTagsInstance.My_Attribute_Secondary_BlockChance = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_Attribute.Secondary.BlockChance"), FString("Chance to halve incoming damage."));

	// Critical Hit Resistance: Reduces critical damage taken by a percentage.
	GameplayTagsInstance.My_Attribute_Secondary_CriticalHitResistance = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_Attribute.Secondary.CriticalHitResistance"), FString("Reduces critical damage taken by a percentage."));

	// Critical Hit Chance: Chance to deal double damage.
	GameplayTagsInstance.My_Attribute_Secondary_CriticalHitChance = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_Attribute.Secondary.CriticalHitChance"), FString("Chance to deal double damage."));

	// Critical Hit Damage: Increases damage dealt by critical hits.
	GameplayTagsInstance.My_Attribute_Secondary_CriticalHitDamage = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_Attribute.Secondary.CriticalHitDamage"), FString("Increases damage dealt by critical hits."));

	/*
	 * Meta Attribute Tag
	*/
	GameplayTagsInstance.My_Attribute_Meta_IncomingXP = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_Attribute.Meta.IncomingXP"), FString("Meta Attribute XP Just as a Bridge"));

	/*
	* Input Tag
	*/
	GameplayTagsInstance.My_InputTag_LMB = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_InputTag.LMB"), FString("Left Mouse Button Input."));
	GameplayTagsInstance.My_InputTag_RMB = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_InputTag.RMB"), FString("Right Mouse Button Input."));
	GameplayTagsInstance.My_InputTag_1 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_InputTag.1"), FString("Input for Key 1."));
	GameplayTagsInstance.My_InputTag_2 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_InputTag.2"), FString("Input for Key 2."));
	GameplayTagsInstance.My_InputTag_3 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_InputTag.3"), FString("Input for Key 3."));
	GameplayTagsInstance.My_InputTag_4 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_InputTag.4"), FString("Input for Key 4."));
	GameplayTagsInstance.My_InputTag_5 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_InputTag.5"), FString("Input for Key 5."));
	GameplayTagsInstance.My_InputTag_Passive_1 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_InputTag.Passive.1"), FString("Passive Input 1 just for Ability"));
	GameplayTagsInstance.My_InputTag_Passive_2 = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_InputTag.Passive.2"), FString("Passive Input 2 just for Ability"));
	GameplayTagsInstance.My_InputTag_Dodge = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_InputTag.Dodge"), FString("Dodge Input."));
	GameplayTagsInstance.My_InputTag_Block = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_InputTag.Block"), FString("Block Input."));

	/*
	* Effect SetbyCaller Tag
	*/
	GameplayTagsInstance.My_EffectData_Damage = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_EffectData.Damage"), FString("Effect Cause Damage"));
	GameplayTagsInstance.My_EffectData_Poise = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_EffectData.Poise"), FString("Poise Damage (stagger threshold check)"));
	GameplayTagsInstance.My_Attack_Unblockable = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_Attack.Unblockable"), FString("Unblockable attack (perilous, dodge only)"));

	/*
	* Effect Granted Tag
	*/
	GameplayTagsInstance.My_EffectGranted_HitReact = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("My_EffectGranted.HitReact"), FString("Tag Granted When Hit Reaction"));


	/*
	 * DamageType Tags
	 */
	GameplayTagsInstance.My_DamageType_Fire = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_DamageType.Fire"),
		FString("Fire elemental damage type")
	);

	GameplayTagsInstance.My_DamageType_Lighting = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_DamageType.Lighting"),
		FString("Lighting elemental damage type")
	);

	GameplayTagsInstance.My_DamageType_Arcane = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_DamageType.Arcane"),
		FString("Arcane magical damage type")
	);

	GameplayTagsInstance.My_DamageType_Physical = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_DamageType.Physical"),
		FString("Physical blunt/sharp damage type")
	);

	/*
	 * Debuff Tags
	 */
	GameplayTagsInstance.My_Debuff_Burn = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Debuff.Burn"),
		FString("Debuff For Fire Damage")
	);
	GameplayTagsInstance.My_Debuff_Stun = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Debuff.Stun"),
		FString("Debuff For Lighting Damage")
	);
	GameplayTagsInstance.My_Debuff_Arcane = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Debuff.Arcane"),
		FString("Debuff For Arcane Damage")
	);
	GameplayTagsInstance.My_Debuff_Physical = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Debuff.Physical"),
		FString("Debuff For Physical Damage")
	);
	/*
	 * Debuff Param
	 */
	GameplayTagsInstance.My_Debuff_Chance = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Debuff.Param.Chance"),
		FString("Debuff Chance")
	);
	GameplayTagsInstance.My_Debuff_Damage = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Debuff.Param.Damage"),
		FString("Debuff Damage")
	);
	GameplayTagsInstance.My_Debuff_Frequency = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Debuff.Param.Frequency"),
		FString("Debuff Frequency")
	);
	GameplayTagsInstance.My_Debuff_Duration = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Debuff.Param.Duration"),
		FString("Debuff Duration")
	);
	/*
	 * Resistance Tags
	 */
	GameplayTagsInstance.My_Attribute_Secondary_Resistance_Fire = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Attribute.Secondary.Resistance.Fire"),
		FString("Reduces incoming fire damage")
	);

	GameplayTagsInstance.My_Attribute_Secondary_Resistance_Lighting = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Attribute.Secondary.Resistance.Lighting"),
		FString("Reduces incoming lighting damage")
	);

	GameplayTagsInstance.My_Attribute_Secondary_Resistance_Arcane = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Attribute.Secondary.Resistance.Arcane"),
		FString("Reduces incoming arcane damage")
	);

	GameplayTagsInstance.My_Attribute_Secondary_Resistance_Physical = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Attribute.Secondary.Resistance.Physical"),
		FString("Reduces incoming physical damage")
	);


	/*
	* Abilities Tags（技能树外：通用能力）
	*/
	GameplayTagsInstance.My_Abilities_Attack = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Attack"),
		FString("Attack Melee Tag (currently enemy MeleeAttack / RangerAttack)")
	);

	GameplayTagsInstance.My_Abilities_Summon = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Summon"),
		FString("Summon Ability Tag")
	);

	GameplayTagsInstance.My_Abilities_HitReact = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.HitReact"),
		FString("Hit React Ability Tag")
	);

	GameplayTagsInstance.My_Abilities_Dodge = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Dodge"),
		FString("Dodge Ability Tag")
	);

	GameplayTagsInstance.My_Abilities_Block = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Block"),
		FString("Block Ability Tag")
	);

	GameplayTagsInstance.My_Abilities_Boss_Enrage = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Boss.Enrage"), FString("Boss Enrage (Phase 2 transition)"));
	GameplayTagsInstance.My_Abilities_Boss_Cleave3 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Boss.Cleave3"), FString("Boss 3-hit cleave combo"));
	GameplayTagsInstance.My_Abilities_Boss_Slam = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Boss.Slam"), FString("Boss perilous heavy slam (unblockable)"));
	GameplayTagsInstance.My_Abilities_Boss_Leap = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Boss.Leap"), FString("Boss leap gap closer (unblockable)"));
	GameplayTagsInstance.My_Abilities_Boss_Fireball = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Boss.Fireball"), FString("Boss 3-fireball spread (Phase 2)"));

	GameplayTagsInstance.My_Abilities_None = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.None"),
		FString("No Ability - like the nullptr for AbilityTag")
	);

	/*
	* SpellTree Ability Tags（技能树内：可解锁 / 装备）
	*/
	GameplayTagsInstance.My_Abilities_Fire_FireBolt = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Fire.FireBolt"),
		FString("FireBolt Ability Tag")
	);

	GameplayTagsInstance.My_Abilities_Fire_FireBlast = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Fire.FireBlast"),
		FString("FireBlast Ability Tag")
	);

	GameplayTagsInstance.My_Abilities_Lighting_Electrocute = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Lighting.Electrocute"),
		FString("Electrocute  Ability Tag")
	);

	GameplayTagsInstance.My_Abilities_Arcane_ArcaneShards = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Arcane.ArcaneShards"),
		FString("ArcaneShards Ability Tag")
	);

	/*
	*  Passive Ability Tags
	*/
	GameplayTagsInstance.My_Abilities_Passive_HaloOfProtection = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Passive.HaloOfProtection"),
		FString("Halo Of Protection Ability Tag")
	);
	GameplayTagsInstance.My_Abilities_Passive_LifeSiphon = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Passive.LifeSiphon"),
		FString("Life Siphon Ability Tag")
	);
	GameplayTagsInstance.My_Abilities_Passive_ManaSiphon = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Passive.ManaSiphon"),
		FString("Mana Siphon Ability Tag")
	);
	
	/*
	* Ability Status Tags
	*/
	GameplayTagsInstance.My_Abilities_Status_Locked = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Status.Locked"),
		FString("Ability Status Locked")
	);

	GameplayTagsInstance.My_Abilities_Status_Eligible = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Status.Eligible"),
		FString("Ability Status Eligible")
	);

	GameplayTagsInstance.My_Abilities_Status_Unlocked = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Status.Unlocked"),
		FString("Ability Status Unlocked")
	);

	GameplayTagsInstance.My_Abilities_Status_Equipped = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Status.Equipped"),
		FString("Ability Status Equipped")
	);

	/*
	* Ability Type Tags
	*/
	GameplayTagsInstance.My_Abilities_Type_Offensive = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Type.Offensive"),
		FString("Ability Type Offensive")
	);

	GameplayTagsInstance.My_Abilities_Type_Passive = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Type.Passive"),
		FString("Ability Type Passive")
	);

	GameplayTagsInstance.My_Abilities_Type_None = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Abilities.Type.None"),
		FString("Ability Type None")
	);

	/*
	* CoolDown
	*/
	GameplayTagsInstance.My_CoolDown_Fire_FireBolt = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_CoolDown.Fire.FireBolt"),
		FString("FireBolt CoolDown Tag")
	);

	GameplayTagsInstance.My_CoolDown_Fire_FireBlast = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_CoolDown.Fire.FireBlast"),
		FString("FireBlast CoolDown Tag")
	);

	GameplayTagsInstance.My_CoolDown_Arcane_ArcaneShards = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_CoolDown.Arcane.ArcaneShards"),
		FString("ArcaneShards CoolDown Tag")
	);

	GameplayTagsInstance.My_CoolDown_Dodge = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_CoolDown.Dodge"),
		FString("Dodge CoolDown Tag")
	);


	/*
	* Combat Socket
	*/
	GameplayTagsInstance.My_CombatSocket_Weapon = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_CombatSocket.Weapon"),
		FString("Attack By Weapon")
	);
	GameplayTagsInstance.My_CombatSocket_LeftHand = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_CombatSocket.LeftHand"),
		FString("Attack By LeftHand")
	);
	GameplayTagsInstance.My_CombatSocket_RightHand = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_CombatSocket.RightHand"),
		FString("Attack By RightHand")
	);
	GameplayTagsInstance.My_CombatSocket_Tail = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_CombatSocket.Tail"),
		FString("Attack By Tail")
	);
	/*
	* Montage Tag
	*/
	GameplayTagsInstance.My_Montage_Attack1 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Montage.Attack.1"),
		FString("Montage Attack 1")
	);
	GameplayTagsInstance.My_Montage_Attack2 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Montage.Attack.2"),
		FString("Montage Attack 2")
	);
	GameplayTagsInstance.My_Montage_Attack3 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Montage.Attack.3"),
		FString("Montage Attack 3")
	);
	GameplayTagsInstance.My_Montage_Attack4 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Montage.Attack.4"),
		FString("Montage Attack 4")
	);

	/*
	* Player Tag
	*/
	GameplayTagsInstance.My_Player_Block_InputPressed = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Player.Block.InputPressed"),
		FString("Block Input Press Callback For Input")
	);
	GameplayTagsInstance.My_Player_Block_InputHeld = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Player.Block.InputHeld"),
		FString("Block Input Held Callback For Input")
	);
	GameplayTagsInstance.My_Player_Block_InputReleased = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Player.Block.InputReleased"),
		FString("Block Input Release Callback For Input")
	);
	GameplayTagsInstance.My_Player_Block_CursorTrace = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Player.Block.CursorTrace"),
		FString("Block Tracing Under Cursor")
	);
	GameplayTagsInstance.My_Player_Status_ShockLoop = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Player.Status.ShockLoop"),
		FString("Be ShockLoop Status When using Electrocute Ability")
	);

	/*
	* State Tags（角色状态）
	*/
	GameplayTagsInstance.My_State_Dodging = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_State.Dodging"),
		FString("Dodging State")
	);
	GameplayTagsInstance.My_State_Dead = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_State.Dead"),
		FString("Dead State")
	);
	GameplayTagsInstance.My_State_HitStun = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_State.HitStun"),
		FString("HitStun State")
	);
	GameplayTagsInstance.My_State_Invulnerable = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_State.Invulnerable"),
		FString("Invulnerable State (i-frame)")
	);
	GameplayTagsInstance.My_State_Blocking = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_State.Blocking"),
		FString("Blocking State")
	);
	GameplayTagsInstance.My_State_ParryWindow = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_State.ParryWindow"),
		FString("Parry Window State")
	);
	GameplayTagsInstance.My_State_Enraged = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_State.Enraged"),
		FString("Boss Enraged State (Phase 2)")
	);

	/*
	* Event Tags（一次性 GameplayEvent）
	*/
	GameplayTagsInstance.My_Event_PerfectDodge = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Event.PerfectDodge"),
		FString("Perfect Dodge Triggered Event")
	);
	GameplayTagsInstance.My_Event_PerfectBlock = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("My_Event.PerfectBlock"),
		FString("Perfect Block Triggered Event")
	);


	// Map: DamageType To  Resistance
	GameplayTagsInstance.DamageToResistance.Add(GameplayTagsInstance.My_DamageType_Fire, GameplayTagsInstance.My_Attribute_Secondary_Resistance_Fire);
	GameplayTagsInstance.DamageToResistance.Add(GameplayTagsInstance.My_DamageType_Lighting, GameplayTagsInstance.My_Attribute_Secondary_Resistance_Lighting);
	GameplayTagsInstance.DamageToResistance.Add(GameplayTagsInstance.My_DamageType_Arcane, GameplayTagsInstance.My_Attribute_Secondary_Resistance_Arcane);
	GameplayTagsInstance.DamageToResistance.Add(GameplayTagsInstance.My_DamageType_Physical, GameplayTagsInstance.My_Attribute_Secondary_Resistance_Physical);

	// Map: DamageType To  Debuff
	GameplayTagsInstance.DamageToDebuff.Add(GameplayTagsInstance.My_DamageType_Fire, GameplayTagsInstance.My_Debuff_Burn);
	GameplayTagsInstance.DamageToDebuff.Add(GameplayTagsInstance.My_DamageType_Lighting, GameplayTagsInstance.My_Debuff_Stun);
	GameplayTagsInstance.DamageToDebuff.Add(GameplayTagsInstance.My_DamageType_Arcane, GameplayTagsInstance.My_Debuff_Arcane);
	GameplayTagsInstance.DamageToDebuff.Add(GameplayTagsInstance.My_DamageType_Physical, GameplayTagsInstance.My_Debuff_Physical);
}
