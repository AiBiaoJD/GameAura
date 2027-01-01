// Copyright ABiao


#include "Aura/Public/My_AbilitySystem/ExeCalc/My_ExeCalc_Damage.h"

#include "AbilitySystemComponent.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "My_AuraGamePlayTags_Singleton.h"
#include "Aura/Public/My_AbilitySystem/My_AuraAttributeSet.h"
#include <Aura/Public/My_AbilitySystem/Data/My_CharacterClassInfo.h>

#include "Aura/AuraLogChannels.h"
#include "Aura/Public/My_AbilitySystem/My_AuraAbilitySystemLibrary.h"
#include "My_Interraction/My_CombatInterface.h"
#include "My_Character/Enemy_Characte.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/DamageType.h"


struct My_AuraDamageStatics
{
	DECLARE_ATTRIBUTE_CAPTUREDEF(Armor);
	DECLARE_ATTRIBUTE_CAPTUREDEF(ArmorPenetration);
	DECLARE_ATTRIBUTE_CAPTUREDEF(BlockChance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitResistance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitChance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(CriticalHitDamage);
	DECLARE_ATTRIBUTE_CAPTUREDEF(FireResistance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(LightingResistance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(ArcaneResistance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(PhysicalResistance);

	My_AuraDamageStatics()
	{
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMy_AuraAttributeSet, Armor, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMy_AuraAttributeSet, ArmorPenetration, Source, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMy_AuraAttributeSet, BlockChance, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMy_AuraAttributeSet, CriticalHitResistance, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMy_AuraAttributeSet, CriticalHitChance, Source, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMy_AuraAttributeSet, CriticalHitDamage, Source, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMy_AuraAttributeSet, FireResistance, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMy_AuraAttributeSet, LightingResistance, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMy_AuraAttributeSet, ArcaneResistance, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMy_AuraAttributeSet, PhysicalResistance, Target, false);
	}
};

static const My_AuraDamageStatics& My_DamageStatics()
{
	static My_AuraDamageStatics My_DStatics;
	return My_DStatics;
}

UMy_ExeCalc_Damage::UMy_ExeCalc_Damage()
{
	RelevantAttributesToCapture.Add(My_DamageStatics().ArmorDef);
	RelevantAttributesToCapture.Add(My_DamageStatics().ArmorPenetrationDef);
	RelevantAttributesToCapture.Add(My_DamageStatics().BlockChanceDef);
	RelevantAttributesToCapture.Add(My_DamageStatics().CriticalHitResistanceDef);
	RelevantAttributesToCapture.Add(My_DamageStatics().CriticalHitChanceDef);
	RelevantAttributesToCapture.Add(My_DamageStatics().CriticalHitDamageDef);
	RelevantAttributesToCapture.Add(My_DamageStatics().FireResistanceDef);
	RelevantAttributesToCapture.Add(My_DamageStatics().LightingResistanceDef);
	RelevantAttributesToCapture.Add(My_DamageStatics().ArcaneResistanceDef);
	RelevantAttributesToCapture.Add(My_DamageStatics().PhysicalResistanceDef);
}


/**
 * Debuff 判定：在算伤害之前，决定这次攻击有没有触发 Debuff。
 *
 * 为什么不用教程那张 TagsToCaptureDefs（Tag -> CaptureDef）Map：
 *   外面已经逐个抓好了 4 个抗性值（TargetFireResistance 等），
 *   这里直接按抗性 Tag 取对应的那个值就行，不需要再造一张表。
 */
static void My_DetermineDebuff(const FGameplayEffectCustomExecutionParameters& ExecutionParams,
                               const FGameplayEffectSpec& Spec,
                               float InTargetFireResistance,
                               float InTargetLightingResistance,
                               float InTargetArcaneResistance,
                               float InTargetPhysicalResistance)
{
	const FMy_AuraGameplayTags& GameplayTags = FMy_AuraGameplayTags::GetInstance();

	for (const TTuple<FGameplayTag, FGameplayTag>& Pair : GameplayTags.DamageToDebuff)
	{
		const FGameplayTag& DamageType = Pair.Key;

		// ① 这个伤害类型这次有没有数据？没有就跳过（说明技能没配这个伤害类型）
		const float TypeDamage = Spec.GetSetByCallerMagnitude(DamageType, false, -1.f);
		if (TypeDamage <= -0.5f) // 用 -0.5 做浮点容差，别写 > -1.f
		{
			continue;
		}

		// ② 施法方配的 Debuff 几率
		const float SourceDebuffChance = Spec.GetSetByCallerMagnitude(GameplayTags.My_Debuff_Chance, false, -1.f);
		if (SourceDebuffChance <= 0.f)
		{
			continue;
		}

		// ③ 被打方对该伤害类型的抗性（复用外面已抓好的值）
		//    用 Find 而不是 operator[]：没配抗性时 operator[] 会断言崩溃
		const FGameplayTag* ResistanceTagPtr = GameplayTags.DamageToResistance.Find(DamageType);
		if (ResistanceTagPtr == nullptr)
		{
			continue;
		}
		const FGameplayTag& ResistanceTag = *ResistanceTagPtr;

		float TargetDebuffResistance = 0.f;
		if (ResistanceTag == GameplayTags.My_Attribute_Secondary_Resistance_Fire)
		{
			TargetDebuffResistance = InTargetFireResistance;
		}
		else if (ResistanceTag == GameplayTags.My_Attribute_Secondary_Resistance_Lighting)
		{
			TargetDebuffResistance = InTargetLightingResistance;
		}
		else if (ResistanceTag == GameplayTags.My_Attribute_Secondary_Resistance_Arcane)
		{
			TargetDebuffResistance = InTargetArcaneResistance;
		}
		else if (ResistanceTag == GameplayTags.My_Attribute_Secondary_Resistance_Physical)
		{
			TargetDebuffResistance = InTargetPhysicalResistance;
		}
		TargetDebuffResistance = FMath::Clamp(TargetDebuffResistance, 0.f, 95.f);

		// ④ 有效几率 = 几率 × (100 - 抗性) / 100
		const float EffectiveDebuffChance = SourceDebuffChance * (100.f - TargetDebuffResistance) / 100.f;

		// ⑤ 掷骰：本次是否触发（0~99 对 0~100，填 100 就是必中）
		const bool bDebuff = FMath::RandRange(0, 99) < EffectiveDebuffChance;

		// 不管有没有触发 Debuff，都把伤害类型写进 Context：
		// HandleIncomingDamage 的飙血判断（近战 = Physical）和以后的元素反应都要靠它区分
		FGameplayEffectContextHandle ContextHandle = Spec.GetContext();
		UMy_AuraAbilitySystemLibrary::SetDamageType(ContextHandle, DamageType);

		if (bDebuff)
		{
			UMy_AuraAbilitySystemLibrary::SetIsSuccessfulDebuff(ContextHandle, true);
		
			const float DebuffDamage    = Spec.GetSetByCallerMagnitude(GameplayTags.My_Debuff_Damage,    false, -1.f);
			const float DebuffDuration  = Spec.GetSetByCallerMagnitude(GameplayTags.My_Debuff_Duration,  false, -1.f);
			const float DebuffFrequency = Spec.GetSetByCallerMagnitude(GameplayTags.My_Debuff_Frequency, false, -1.f);
			
			UMy_AuraAbilitySystemLibrary::SetDebuffDamage(ContextHandle, DebuffDamage);
			UMy_AuraAbilitySystemLibrary::SetDebuffDuration(ContextHandle, DebuffDuration);
			UMy_AuraAbilitySystemLibrary::SetDebuffFrequency(ContextHandle, DebuffFrequency);
		}
	}
}

/* =====================================================================
 * 伤害结算管线（唯一入口 Execute_Implementation）：
 *   阶段 0  取上下文 + 空指针守卫
 *   阶段 1  防御判定：无敌帧 / 完美格挡（命中被吃掉 → 早退，不输出 IncomingDamage）
 *   阶段 2  捕获属性（攻/防双方）
 *   阶段 3  Debuff 判定（掷骰 + 写 Context）
 *   阶段 4  伤害计算：4.1 抗性 → 4.2 格挡 → 4.3 护甲 → 4.4 暴击 → 4.5 径向衰减
 *   阶段 5  输出 IncomingDamage
 * 每个阶段一个 static 函数，只读写 FMy_DamageCalcContext；加新规则往对应阶段里加。
 * ===================================================================== */

namespace
{
	/** 一次结算的上下文：步骤之间传它，避免 Execute_Implementation 里散落一堆局部变量 */
	struct FMy_DamageCalcContext
	{
		const UAbilitySystemComponent* SourceASC = nullptr;
		UAbilitySystemComponent* TargetASC = nullptr;
		AActor* SourceAvatar = nullptr;
		AActor* TargetAvatar = nullptr;

		const FGameplayEffectSpec* Spec = nullptr;
		FGameplayEffectContextHandle EffectContextHandle;
		FAggregatorEvaluateParameters EvaluateParameters;

		int32 SourceLevel = 1;
		int32 TargetLevel = 1;

		bool bUnblockable = false;   // 危招（GE DynamicAssetTags 带 My_Attack.Unblockable）：不可格挡
		bool bPlayerBlocked = false; // 玩家按住普通格挡（×0.2）
		bool bIsBlocked = false;     // 本次被格挡（随机格挡或玩家格挡）→ 不暴击

		// 目标属性
		float TargetBlockChance = 0.f;
		float TargetArmor = 0.f;
		float TargetCriticalHitResistance = 0.f;
		float TargetFireResistance = 0.f;
		float TargetLightingResistance = 0.f;
		float TargetArcaneResistance = 0.f;
		float TargetPhysicalResistance = 0.f;

		// 源属性
		float SourceArmorPenetration = 0.f;
		float SourceCriticalHitChance = 0.f;
		float SourceCriticalHitDamage = 1.f;

		float Damage = 0.f;
	};

	/* 阶段 1：防御判定。
	 * 返回 true = 这次攻击被吃掉：不输出 IncomingDamage → PostGameplayEffectExecute / HandleIncomingDamage 都不跑
	 *   - 无敌帧（My_State.Invulnerable）：整下落空；闪避中（My_State.Dodging）→ 发完美闪避事件
	 *   - 完美格挡（Blocking + ParryWindow）：免伤 + 发完美格挡事件 + 攻击者吃 HitReact；危招不可格挡
	 *   - 普通格挡（只有 Blocking）：记 bPlayerBlocked，×0.2 留到阶段 4.2
	 * 放在 Debuff 掷骰 / 径向伤害之前：早退才能保证「这一下完全没打中」 */
	static bool My_HandleDefense(FMy_DamageCalcContext& Ctx)
	{
		const FMy_AuraGameplayTags& Tags = FMy_AuraGameplayTags::GetInstance();

		if (Ctx.TargetASC->HasMatchingGameplayTag(Tags.My_State_Invulnerable))
		{
			if (Ctx.TargetASC->HasMatchingGameplayTag(Tags.My_State_Dodging))
			{
				FGameplayEventData Payload;
				Payload.EventTag = Tags.My_Event_PerfectDodge;
				Payload.Instigator = Ctx.SourceAvatar;
				Payload.Target = Ctx.TargetAvatar;
				Ctx.TargetASC->HandleGameplayEvent(Payload.EventTag, &Payload);
			}
			return true;
		}

		if (!Ctx.bUnblockable && Ctx.TargetASC->HasMatchingGameplayTag(Tags.My_State_Blocking))
		{
			if (Ctx.TargetASC->HasMatchingGameplayTag(Tags.My_State_ParryWindow))
			{
				// 完美格挡：事件给格挡 GA，由它在拥有者本机播 Cue（不走 ExecuteGameplayCue 多播）
				FGameplayEventData Payload;
				Payload.EventTag = Tags.My_Event_PerfectBlock;
				Payload.Instigator = Ctx.SourceAvatar;
				Payload.Target = Ctx.TargetAvatar;
				Ctx.TargetASC->HandleGameplayEvent(Payload.EventTag, &Payload);

				// 攻击者吃硬直（Boss 可关 bStaggerOnParry：弹反只免伤不打断连招）
				const AEnemy_Characte* Enemy = Cast<AEnemy_Characte>(Ctx.SourceAvatar);
				if (Enemy == nullptr || Enemy->bStaggerOnParry)
				{
					FGameplayTagContainer HitReactTags;
					HitReactTags.AddTag(Tags.My_EffectGranted_HitReact);
					const_cast<UAbilitySystemComponent*>(Ctx.SourceASC)->TryActivateAbilitiesByTag(HitReactTags);
				}
				return true;
			}
			Ctx.bPlayerBlocked = true;
		}
		return false;
	}

	/* 阶段 2：捕获攻/防双方属性，并做非负钳制 */
	static void My_CaptureAttributes(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FMy_DamageCalcContext& Ctx)
	{
		ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(My_DamageStatics().BlockChanceDef, Ctx.EvaluateParameters, Ctx.TargetBlockChance);
		ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(My_DamageStatics().ArmorDef, Ctx.EvaluateParameters, Ctx.TargetArmor);
		ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(My_DamageStatics().CriticalHitResistanceDef, Ctx.EvaluateParameters, Ctx.TargetCriticalHitResistance);
		ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(My_DamageStatics().ArmorPenetrationDef, Ctx.EvaluateParameters, Ctx.SourceArmorPenetration);
		ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(My_DamageStatics().CriticalHitChanceDef, Ctx.EvaluateParameters, Ctx.SourceCriticalHitChance);
		ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(My_DamageStatics().CriticalHitDamageDef, Ctx.EvaluateParameters, Ctx.SourceCriticalHitDamage);
		ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(My_DamageStatics().FireResistanceDef, Ctx.EvaluateParameters, Ctx.TargetFireResistance);
		ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(My_DamageStatics().LightingResistanceDef, Ctx.EvaluateParameters, Ctx.TargetLightingResistance);
		ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(My_DamageStatics().ArcaneResistanceDef, Ctx.EvaluateParameters, Ctx.TargetArcaneResistance);
		ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(My_DamageStatics().PhysicalResistanceDef, Ctx.EvaluateParameters, Ctx.TargetPhysicalResistance);

		Ctx.TargetBlockChance = FMath::Max(0.f, Ctx.TargetBlockChance);
		Ctx.TargetArmor = FMath::Max(0.f, Ctx.TargetArmor);
		Ctx.TargetCriticalHitResistance = FMath::Max(0.f, Ctx.TargetCriticalHitResistance);
		Ctx.SourceArmorPenetration = FMath::Max(0.f, Ctx.SourceArmorPenetration);
		Ctx.SourceCriticalHitChance = FMath::Max(0.f, Ctx.SourceCriticalHitChance);
		Ctx.SourceCriticalHitDamage = FMath::Max(1.f, Ctx.SourceCriticalHitDamage); // 暴击伤害至少 1 倍
		Ctx.TargetFireResistance = FMath::Max(0.f, Ctx.TargetFireResistance);
		Ctx.TargetLightingResistance = FMath::Max(0.f, Ctx.TargetLightingResistance);
		Ctx.TargetArcaneResistance = FMath::Max(0.f, Ctx.TargetArcaneResistance);
		Ctx.TargetPhysicalResistance = FMath::Max(0.f, Ctx.TargetPhysicalResistance);
	}

	/* 阶段 4.1：抗性。4 种伤害类型各自的 SetByCaller 数值 × 目标对应抗性，累加到 Damage */
	static void My_ApplyResistance(FMy_DamageCalcContext& Ctx)
	{
		const FMy_AuraGameplayTags& Tags = FMy_AuraGameplayTags::GetInstance();
		for (const auto& Pair : Tags.DamageToResistance)
		{
			const float DamageValue = Ctx.Spec->GetSetByCallerMagnitude(Pair.Key, false, 0.f);
			float ResistanceValue = 0.f;
			if (Pair.Value == Tags.My_Attribute_Secondary_Resistance_Fire) { ResistanceValue = Ctx.TargetFireResistance; }
			else if (Pair.Value == Tags.My_Attribute_Secondary_Resistance_Lighting) { ResistanceValue = Ctx.TargetLightingResistance; }
			else if (Pair.Value == Tags.My_Attribute_Secondary_Resistance_Arcane) { ResistanceValue = Ctx.TargetArcaneResistance; }
			else if (Pair.Value == Tags.My_Attribute_Secondary_Resistance_Physical) { ResistanceValue = Ctx.TargetPhysicalResistance; }
			else { UE_LOG(LogTemp, Warning, TEXT("Unknown damage resistance type: %s"), *Pair.Value.ToString()); }
			ResistanceValue = FMath::Clamp(ResistanceValue, 0.f, 95.f);
			Ctx.Damage += DamageValue * (100.f - ResistanceValue) / 100.f;
		}
	}

	/* 阶段 4.2：格挡。玩家按住普通格挡时不再掷骰（避免两次减伤叠加） */
	static void My_ApplyBlock(FMy_DamageCalcContext& Ctx)
	{
		Ctx.bIsBlocked = false;
		if (!Ctx.bPlayerBlocked)
		{
			Ctx.bIsBlocked = FMath::RandRange(0.f, 1.f) <= Ctx.TargetBlockChance;
		}
		UMy_AuraAbilitySystemLibrary::SetIsBlockedHit(Ctx.EffectContextHandle, Ctx.bIsBlocked || Ctx.bPlayerBlocked);
		if (Ctx.bIsBlocked) { Ctx.Damage *= 0.5f; }       // 随机格挡：减半
		if (Ctx.bPlayerBlocked) { Ctx.Damage *= 0.2f; }  // 玩家格挡：吃 20%
	}

	/* 阶段 4.3：护甲穿透 → 护甲减伤（减伤上限 95%，避免完全免疫） */
	static void My_ApplyArmor(FMy_DamageCalcContext& Ctx)
	{
		UMy_CharacterClassInfo* CharacterClassInfo = UMy_AuraAbilitySystemLibrary::GetCharacterClassInfo(Ctx.SourceAvatar);
		FRealCurve* ArmorPenetrationCurve = CharacterClassInfo->DamageCalculationCoefficients->FindCurve(FName("ArmorPenetration"), FString());
		FRealCurve* EffectiveArmorCurve = CharacterClassInfo->DamageCalculationCoefficients->FindCurve(FName("EffectiveArmor"), FString());
		const float ArmorPenetrationCoefficient = ArmorPenetrationCurve->Eval(Ctx.SourceLevel);
		const float EffectiveArmorCoefficient = EffectiveArmorCurve->Eval(Ctx.TargetLevel);

		const float EffectivePenetration = FMath::Clamp(Ctx.SourceArmorPenetration * ArmorPenetrationCoefficient, 0.f, 1.f);
		const float EffectiveArmor = (1.f - EffectivePenetration) * Ctx.TargetArmor;
		const float ArmorDamageReduction = FMath::Clamp(EffectiveArmor * EffectiveArmorCoefficient, 0.f, 95.f);
		Ctx.Damage *= (100.f - ArmorDamageReduction) / 100.f;
	}

	/* 阶段 4.4：暴击（被格挡时不暴击） */
	static void My_ApplyCritical(FMy_DamageCalcContext& Ctx)
	{
		if (Ctx.bIsBlocked) { return; }
		UMy_CharacterClassInfo* CharacterClassInfo = UMy_AuraAbilitySystemLibrary::GetCharacterClassInfo(Ctx.SourceAvatar);
		FRealCurve* CriticalHitResistanceCurve = CharacterClassInfo->DamageCalculationCoefficients->FindCurve(FName("CriticalHitResistance"), FString());
		const float CriticalHitResistanceCoefficient = CriticalHitResistanceCurve->Eval(Ctx.TargetLevel);

		const float EffectiveCritChance = FMath::Max(0.f, Ctx.SourceCriticalHitChance - Ctx.TargetCriticalHitResistance * CriticalHitResistanceCoefficient);
		const bool bIsCritical = FMath::RandRange(0.f, 1.f) < EffectiveCritChance;
		UMy_AuraAbilitySystemLibrary::SetIsCriticalHit(Ctx.EffectContextHandle, bIsCritical);
		if (bIsCritical) { Ctx.Damage *= Ctx.SourceCriticalHitDamage; }
	}

	/* 阶段 4.5：径向伤害的距离衰减。
	 * 借引擎 ApplyRadialDamageWithFalloff 算衰减（不真扣血）：它内部对目标 TakeDamage → OnDamageDelegate.Broadcast，
	 * 先挂 lambda 按引用截住返回值，用完必须 Remove（捕获的是栈上 Ctx 的引用）。
	 * 必须在抗性循环之外、Damage 最终值上只衰减一次。 */
	static void My_ApplyRadialFalloff(FMy_DamageCalcContext& Ctx)
	{
		if (!UMy_AuraAbilitySystemLibrary::IsRadialDamage(Ctx.EffectContextHandle)) { return; }
		if (!Ctx.TargetAvatar->Implements<UMy_CombatInterface>()) { return; }
		IMy_CombatInterface* CombatInterface = Cast<IMy_CombatInterface>(Ctx.TargetAvatar);
		if (CombatInterface == nullptr) { return; }

		FDelegateHandle DamageHandle = CombatInterface->GetOnDamageSignature().AddLambda(
			[&Ctx](float DamageAmount) { Ctx.Damage = DamageAmount; });

		UGameplayStatics::ApplyRadialDamageWithFalloff(
			Ctx.TargetAvatar, Ctx.Damage, 0.f,
			UMy_AuraAbilitySystemLibrary::GetRadialDamageOrigin(Ctx.EffectContextHandle),
			UMy_AuraAbilitySystemLibrary::GetRadialDamageInnerRadius(Ctx.EffectContextHandle),
			UMy_AuraAbilitySystemLibrary::GetRadialDamageOuterRadius(Ctx.EffectContextHandle),
			1.f, UDamageType::StaticClass(), TArray<AActor*>(), Ctx.SourceAvatar, nullptr);

		CombatInterface->GetOnDamageSignature().Remove(DamageHandle);
	}
}

void UMy_ExeCalc_Damage::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	// ===== 阶段 0：取上下文 + 空指针守卫 =====
	FMy_DamageCalcContext Ctx;
	Ctx.SourceASC = ExecutionParams.GetSourceAbilitySystemComponent();
	Ctx.TargetASC = ExecutionParams.GetTargetAbilitySystemComponent();
	Ctx.SourceAvatar = Ctx.SourceASC ? Ctx.SourceASC->GetAvatarActor() : nullptr;
	Ctx.TargetAvatar = Ctx.TargetASC ? Ctx.TargetASC->GetAvatarActor() : nullptr;

	// 四个指针都可能为空（目标被销毁 / 组件 Unregister 后弱指针变空）→ 直接返回，不算伤害
	if (Ctx.SourceASC == nullptr || Ctx.TargetASC == nullptr || Ctx.SourceAvatar == nullptr || Ctx.TargetAvatar == nullptr)
	{
		return;
	}

	Ctx.Spec = &ExecutionParams.GetOwningSpec();
	Ctx.EffectContextHandle = Ctx.Spec->GetContext();
	Ctx.EvaluateParameters.SourceTags = Ctx.Spec->CapturedSourceTags.GetAggregatedTags();
	Ctx.EvaluateParameters.TargetTags = Ctx.Spec->CapturedTargetTags.GetAggregatedTags();
	Ctx.bUnblockable = Ctx.Spec->GetDynamicAssetTags().HasTag(FMy_AuraGameplayTags::GetInstance().My_Attack_Unblockable);

	// 削韧：SetByCaller → Context（HandleIncomingDamage 用它和 Boss 削韧阈值比）
	UMy_AuraAbilitySystemLibrary::SetPoiseDamage(Ctx.EffectContextHandle,
		Ctx.Spec->GetSetByCallerMagnitude(FMy_AuraGameplayTags::GetInstance().My_EffectData_Poise, false, 0.f));

	if (Ctx.SourceAvatar->Implements<UMy_CombatInterface>())
	{
		Ctx.SourceLevel = IMy_CombatInterface::Execute_GetPlayerLevel(Ctx.SourceAvatar);
	}
	if (Ctx.TargetAvatar->Implements<UMy_CombatInterface>())
	{
		Ctx.TargetLevel = IMy_CombatInterface::Execute_GetPlayerLevel(Ctx.TargetAvatar);
	}

	// ===== 阶段 1：防御判定（无敌帧 / 完美格挡 → 早退）=====
	if (My_HandleDefense(Ctx))
	{
		return;
	}

	// ===== 阶段 2：捕获属性 =====
	My_CaptureAttributes(ExecutionParams, Ctx);

	// ===== 阶段 3：Debuff 判定（复用刚抓好的抗性值）=====
	My_DetermineDebuff(ExecutionParams, *Ctx.Spec, Ctx.TargetFireResistance, Ctx.TargetLightingResistance, Ctx.TargetArcaneResistance, Ctx.TargetPhysicalResistance);

	// ===== 阶段 4：伤害计算 =====
	My_ApplyResistance(Ctx);    // 4.1 抗性
	My_ApplyBlock(Ctx);         // 4.2 格挡（随机格挡 / 玩家格挡）
	My_ApplyArmor(Ctx);         // 4.3 护甲穿透 + 护甲减伤
	My_ApplyCritical(Ctx);      // 4.4 暴击
	My_ApplyRadialFalloff(Ctx); // 4.5 径向伤害距离衰减

	// ===== 阶段 5：输出最终伤害 =====
	OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(
		UMy_AuraAttributeSet::GetIncomingDamageAttribute(),
		EGameplayModOp::Additive,
		Ctx.Damage
	));
}
