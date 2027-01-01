// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"

/**
 * AuraGameplayTags
 *
 * Singleton Containing native Gameplay Tags
 */

struct FMy_AuraGameplayTags
{
public:
	static const FMy_AuraGameplayTags& GetInstance() { return GameplayTagsInstance; } //全局访问入口，const引用防拷贝
	static void InitializeNativeGameplayTags(); //静态方法，操作静态实例

	// ===== 一、属性 Attribute =====

	// 主属性
	FGameplayTag My_Attribute_Primary_Strength;
	FGameplayTag My_Attribute_Primary_Intelligence;
	FGameplayTag My_Attribute_Primary_Resilience;
	FGameplayTag My_Attribute_Primary_VIgor;

	// 次属性
	FGameplayTag My_Attribute_Secondary_Armor;
	FGameplayTag My_Attribute_Secondary_ArmorPenetration;
	FGameplayTag My_Attribute_Secondary_HealthRegeneration;
	FGameplayTag My_Attribute_Secondary_ManaRegeneration;
	FGameplayTag My_Attribute_Secondary_MaxMana;
	FGameplayTag My_Attribute_Secondary_MaxHealth;
	FGameplayTag My_Attribute_Secondary_BlockChance;
	FGameplayTag My_Attribute_Secondary_CriticalHitResistance;
	FGameplayTag My_Attribute_Secondary_CriticalHitChance;
	FGameplayTag My_Attribute_Secondary_CriticalHitDamage;
	FGameplayTag My_Attribute_Secondary_Resistance_Fire;
	FGameplayTag My_Attribute_Secondary_Resistance_Lighting;
	FGameplayTag My_Attribute_Secondary_Resistance_Arcane;
	FGameplayTag My_Attribute_Secondary_Resistance_Physical;

	// 元属性（不直接参与战斗计算）
	FGameplayTag My_Attribute_Meta_IncomingXP;

	// ===== 二、输入 Input =====

	// 主动技能槽位
	FGameplayTag My_InputTag_LMB;
	FGameplayTag My_InputTag_RMB;
	FGameplayTag My_InputTag_1;
	FGameplayTag My_InputTag_2;
	FGameplayTag My_InputTag_3;
	FGameplayTag My_InputTag_4;
	FGameplayTag My_InputTag_5;

	// 被动技能槽位
	FGameplayTag My_InputTag_Passive_1;
	FGameplayTag My_InputTag_Passive_2;

	// 闪避（技能树外的常驻能力，不占主动技能槽）
	FGameplayTag My_InputTag_Dodge;

	// 格挡（技能树外的常驻能力，不占主动技能槽）
	FGameplayTag My_InputTag_Block;


	// ===== 三、伤害与减益 Damage / Debuff =====

	// 伤害类型
	FGameplayTag My_DamageType_Fire;
	FGameplayTag My_DamageType_Lighting;
	FGameplayTag My_DamageType_Arcane;
	FGameplayTag My_DamageType_Physical;

	// 减益类型
	FGameplayTag My_Debuff_Burn;
	FGameplayTag My_Debuff_Stun;
	FGameplayTag My_Debuff_Arcane;
	FGameplayTag My_Debuff_Physical;

	// 减益参数（GE 的 SetByCaller）
	FGameplayTag My_Debuff_Chance;
	FGameplayTag My_Debuff_Damage;
	FGameplayTag My_Debuff_Frequency;
	FGameplayTag My_Debuff_Duration;

	// 伤害数值（GE 的 SetByCaller）
	FGameplayTag My_EffectData_Damage;
	// 削韧 / 冲击力（GE 的 SetByCaller；ExecCalc 写进 Context，HandleIncomingDamage 判 Boss 是否被打断）
	FGameplayTag My_EffectData_Poise;

	// 攻击属性标签（伤害 GE 的 DynamicAssetTags）
	// 危招：不可格挡（完美格挡 / 普通格挡都不生效），只能用闪避无敌帧躲
	FGameplayTag My_Attack_Unblockable;

	// GE 授予的标签
	FGameplayTag My_EffectGranted_HitReact;

	// ===== 四、技能标识 Ability =====
	// 这一层回答「是哪个技能」：写进 GA 的 AbilityTags，也是技能树的 AbilityTag

	// ---- 4.1 技能树内：会出现在 SpellTree，玩家可解锁 / 装备 ----

	// 主动技能
	FGameplayTag My_Abilities_Fire_FireBolt;
	FGameplayTag My_Abilities_Fire_FireBlast;
	FGameplayTag My_Abilities_Lighting_Electrocute;
	FGameplayTag My_Abilities_Arcane_ArcaneShards;

	// 被动技能
	FGameplayTag My_Abilities_Passive_HaloOfProtection;
	FGameplayTag My_Abilities_Passive_LifeSiphon;
	FGameplayTag My_Abilities_Passive_ManaSiphon;

	// ---- 4.2 技能树外：通用能力，不进技能树、不占玩家技能槽 ----

	FGameplayTag My_Abilities_Attack; // 目前是敌人在用（MeleeAttack / RangerAttack）；玩家近战普攻预留（以后绑 LMB）
	FGameplayTag My_Abilities_Summon; // 敌人召唤
	FGameplayTag My_Abilities_HitReact; // 受击，暂时没使用
	FGameplayTag My_Abilities_Dodge; // 闪避，绑 My_InputTag.Dodge
	FGameplayTag My_Abilities_Block; // 格挡，绑 My_InputTag.Block

	// Boss 招式（My_BossCombatComponent 的招式表按这些 Tag 激活对应 GA）
	FGameplayTag My_Abilities_Boss_Enrage;   // 发怒（Phase 2 过场）
	FGameplayTag My_Abilities_Boss_Cleave3;  // 三段挥砍
	FGameplayTag My_Abilities_Boss_Slam;     // 重劈（危招，不可格挡）
	FGameplayTag My_Abilities_Boss_Leap;     // 跳劈突进（危招，不可格挡）
	FGameplayTag My_Abilities_Boss_Fireball; // 三连火球（Phase 2 解锁）

	// ---- 4.3 空技能哨兵 ----
	// 表示"这个槽位没有技能"，等价于 AbilityTag 的 nullptr。
	// 取消选中 / 蓝图里没配 AbilityTag 时用它占位。
	// 判断用：Tag.MatchesTag(My_Abilities_None)
	FGameplayTag My_Abilities_None;


	// ===== 五、技能状态与类型 Status / Type =====

	// 状态：技能树里每个技能当前处于哪一档
	FGameplayTag My_Abilities_Status_Locked;
	FGameplayTag My_Abilities_Status_Eligible;
	FGameplayTag My_Abilities_Status_Unlocked;
	FGameplayTag My_Abilities_Status_Equipped;

	// 类型：技能分类（攻击型 / 被动型）
	FGameplayTag My_Abilities_Type_Offensive;
	FGameplayTag My_Abilities_Type_Passive;
	// 空类型哨兵：与 4.3 的 None 是两层，别混用。
	// None 比的是"是哪个技能"，Type_None 比的是"是哪类技能"。当前项目尚未使用。
	FGameplayTag My_Abilities_Type_None;


	// ===== 六、冷却 Cooldown =====
	// 与技能一一对应，GE_Cooldown_XXX 用 SetByCaller 读它

	FGameplayTag My_CoolDown_Fire_FireBolt;
	FGameplayTag My_CoolDown_Fire_FireBlast;
	FGameplayTag My_CoolDown_Arcane_ArcaneShards;
	FGameplayTag My_CoolDown_Dodge;


	// ===== 七、动画与插槽 Montage / Socket =====

	// 武器插槽
	FGameplayTag My_CombatSocket_Weapon;
	FGameplayTag My_CombatSocket_LeftHand;
	FGameplayTag My_CombatSocket_RightHand;
	FGameplayTag My_CombatSocket_Tail;

	// 近战连击蒙太奇
	FGameplayTag My_Montage_Attack1;
	FGameplayTag My_Montage_Attack2;
	FGameplayTag My_Montage_Attack3;
	FGameplayTag My_Montage_Attack4;


	// ===== 八、玩家状态 Player =====
	FGameplayTag My_Player_Block_InputPressed;
	FGameplayTag My_Player_Block_InputReleased;
	FGameplayTag My_Player_Block_InputHeld;
	FGameplayTag My_Player_Block_CursorTrace;
	FGameplayTag My_Player_Status_ShockLoop;
	
	// ===== 九、状态 State =====
	// 角色当前处于什么状态：闪避中 / 已死亡 / 受击硬直 / 无敌帧
	// 用法：GA 的 ActivationOwnedTags / ActivationBlockedTags、GE 的 GrantedTags

	FGameplayTag My_State_Dodging;
	FGameplayTag My_State_Dead;
	FGameplayTag My_State_HitStun;
	FGameplayTag My_State_Invulnerable;
	FGameplayTag My_State_Blocking;      // 按住格挡中（My_GA_Block 的 ActivationOwnedTags）
	FGameplayTag My_State_ParryWindow;   // 弹反窗口（按下格挡后 0.18s 内）
	FGameplayTag My_State_Enraged;       // Boss 发怒（Phase 2）：移速/攻速提升 + Hyper Armor


	// ===== 十、事件 Event =====
	// 一次性 GameplayEvent：ASC->HandleGameplayEvent / WaitGameplayEvent 接

	FGameplayTag My_Event_PerfectDodge; // 无敌帧 + 闪避中挡掉一次伤害（完美闪避），发给闪避 GA
	FGameplayTag My_Event_PerfectBlock; // 弹反窗口内挡掉一次伤害（完美格挡）


	TMap<FGameplayTag, FGameplayTag> DamageToResistance;
	TMap<FGameplayTag, FGameplayTag> DamageToDebuff;

private:
	static FMy_AuraGameplayTags GameplayTagsInstance; // C++：声明，必须在这里
};
