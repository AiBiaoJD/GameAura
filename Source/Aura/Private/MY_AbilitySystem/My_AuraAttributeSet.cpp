// Copyright ABiao


#include "Aura/Public/My_AbilitySystem/My_AuraAttributeSet.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayEffectExtension.h"
#include "My_AuraGamePlayTags_Singleton.h"
#include "Aura/AuraLogChannels.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "Aura/Public/My_AbilitySystem/My_AuraAbilitySystemLibrary.h"
#include "My_Controler/My_Aura_Controller.h"
#include "My_Interraction/My_CombatInterface.h"
#include "My_Interraction/My_PlayerInterface.h"
#include "My_Character/MyCharacter_Base.h"
#include "TimerManager.h"
#include "Net/UnrealNetwork.h"

UMy_AuraAttributeSet::UMy_AuraAttributeSet()
{
	const FMy_AuraGameplayTags& GameplayTags = FMy_AuraGameplayTags::GetInstance();

	// 添加 Primary Attributes
	M_TagsToAttribute.Add(GameplayTags.My_Attribute_Primary_Strength, GetStrengthAttribute);
	M_TagsToAttribute.Add(GameplayTags.My_Attribute_Primary_Intelligence, GetIntelligenceAttribute);
	M_TagsToAttribute.Add(GameplayTags.My_Attribute_Primary_Resilience, GetResilienceAttribute);
	M_TagsToAttribute.Add(GameplayTags.My_Attribute_Primary_VIgor, GetVIgorAttribute);

	// 添加 Secondary Attributes
	M_TagsToAttribute.Add(GameplayTags.My_Attribute_Secondary_Armor, GetArmorAttribute);
	M_TagsToAttribute.Add(GameplayTags.My_Attribute_Secondary_ArmorPenetration, GetArmorPenetrationAttribute);
	M_TagsToAttribute.Add(GameplayTags.My_Attribute_Secondary_HealthRegeneration, GetHealthRegenerationAttribute);
	M_TagsToAttribute.Add(GameplayTags.My_Attribute_Secondary_ManaRegeneration, GetManaRegenerationAttribute);
	M_TagsToAttribute.Add(GameplayTags.My_Attribute_Secondary_MaxMana, GetMaxManaAttribute);
	M_TagsToAttribute.Add(GameplayTags.My_Attribute_Secondary_MaxHealth, GetMaxHealthAttribute);
	M_TagsToAttribute.Add(GameplayTags.My_Attribute_Secondary_BlockChance, GetBlockChanceAttribute);
	M_TagsToAttribute.Add(GameplayTags.My_Attribute_Secondary_CriticalHitResistance, GetCriticalHitResistanceAttribute);
	M_TagsToAttribute.Add(GameplayTags.My_Attribute_Secondary_CriticalHitChance, GetCriticalHitChanceAttribute);
	M_TagsToAttribute.Add(GameplayTags.My_Attribute_Secondary_CriticalHitDamage, GetCriticalHitDamageAttribute);
	M_TagsToAttribute.Add(GameplayTags.My_Attribute_Secondary_Resistance_Fire, GetFireResistanceAttribute);
	M_TagsToAttribute.Add(GameplayTags.My_Attribute_Secondary_Resistance_Lighting, GetLightingResistanceAttribute);
	M_TagsToAttribute.Add(GameplayTags.My_Attribute_Secondary_Resistance_Arcane, GetArcaneResistanceAttribute);
	M_TagsToAttribute.Add(GameplayTags.My_Attribute_Secondary_Resistance_Physical, GetPhysicalResistanceAttribute);
}

//服务器通知客户端各种ATTribute的更新情况
void UMy_AuraAttributeSet::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	//Replicate 无条件的复制，总是有调用OnRep，即时相同
	//---- Primary ATTribute -----
	DOREPLIFETIME_CONDITION_NOTIFY(UMy_AuraAttributeSet, Strength, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMy_AuraAttributeSet, Intelligence, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMy_AuraAttributeSet, Resilience, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMy_AuraAttributeSet, VIgor, COND_None, REPNOTIFY_Always);


	//---- Vital ATTribute -----
	DOREPLIFETIME_CONDITION_NOTIFY(UMy_AuraAttributeSet, Health, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMy_AuraAttributeSet, MaxHealth, COND_None, REPNOTIFY_Always);


	//---- Second Attribute -----
	DOREPLIFETIME_CONDITION_NOTIFY(UMy_AuraAttributeSet, Armor, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMy_AuraAttributeSet, ArmorPenetration, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMy_AuraAttributeSet, HealthRegeneration, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMy_AuraAttributeSet, ManaRegeneration, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMy_AuraAttributeSet, Mana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMy_AuraAttributeSet, MaxMana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMy_AuraAttributeSet, FireResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMy_AuraAttributeSet, LightingResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMy_AuraAttributeSet, ArcaneResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMy_AuraAttributeSet, PhysicalResistance, COND_None, REPNOTIFY_Always);

	//---- Third Attribute -----
	DOREPLIFETIME_CONDITION_NOTIFY(UMy_AuraAttributeSet, BlockChance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMy_AuraAttributeSet, CriticalHitResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMy_AuraAttributeSet, CriticalHitChance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UMy_AuraAttributeSet, CriticalHitDamage, COND_None, REPNOTIFY_Always);
}

//在ATTribute修改之前进行相关处理，主要避免Attribute里面的数据非法，属于Attribute核心逻辑
//GetGameplayAttributeValueChangeDelegate与这个不同，这个是在获取委托，主要处理UI更新和音效
void UMy_AuraAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxHealth());
	}
	if (Attribute == GetManaAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxMana());
	}
	if (Attribute == GetMaxManaAttribute())
	{
		SetMana(FMath::Min(GetMana(), NewValue));
	}
	if (Attribute == GetMaxHealthAttribute())
	{
		SetHealth(FMath::Min(GetHealth(), NewValue));
	}
}

void UMy_AuraAttributeSet::PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
	Super::PostAttributeChange(Attribute, OldValue, NewValue);

	//四个 Primary 属性都是 Secondary GE 里那些公式的输入（Vigor→MaxHealth、
	//Intelligence→MaxMana、Strength/Resilience→Armor 等），任意一个变了都要重算。
	//但 Infinite GE 里的 MMC 只在应用那一刻求值一次，输入变了它不会自己重算。
	//这里延迟到帧末重新应用 Secondary GE，放帧末是为了避开当前 GE 的执行栈
	//（在栈内移除/重加 GE 容易撞到聚合器重入）。
	if (Attribute == GetStrengthAttribute() || Attribute == GetIntelligenceAttribute() ||
		Attribute == GetResilienceAttribute() || Attribute == GetVIgorAttribute())
	{
		if (AMyCharacter_Base* Char = Cast<AMyCharacter_Base>(GetOwningActor()))
		{
			if (UWorld* World = GetWorld())
			{
				World->GetTimerManager().SetTimerForNextTick(
					FTimerDelegate::CreateUObject(Char, &AMyCharacter_Base::RefreshSecondaryAttributes, false));
			}
		}
	}
}

//在 GameplayEffect 执行完毕后调用
void UMy_AuraAttributeSet::PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	FMy_EffectProperties Props;
	SetEffectProperty(Data, Props);

	// ★★ 已经死了就不再处理任何 GE（含 Debuff DOT 的 tick）
	if (Props.TargetCharacter &&
		Props.TargetCharacter->Implements<UMy_CombatInterface>() &&
		IMy_CombatInterface::Execute_IsDead(Props.TargetCharacter))
	{
		return;
	}

	if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		SetHealth(FMath::Clamp(GetHealth(), 0, GetMaxHealth()));
	}
	if (Data.EvaluatedData.Attribute == GetManaAttribute())
	{
		SetMana(FMath::Clamp(GetMana(), 0, GetMaxMana()));
	}

	if (Data.EvaluatedData.Attribute == GetIncomingDamageAttribute()) // 这个属性只会在服务器变化
	{
		HandleIncomingDamage(Props);
	}

	if (Data.EvaluatedData.Attribute == GetIncomingXPAttribute())
	{
		HandleIncomingXP(Props);
	}
}

void UMy_AuraAttributeSet::HandleIncomingDamage(const FMy_EffectProperties& Props)
{
	const float LocalIncomingDamage = GetIncomingDamage();
	SetIncomingDamage(0.f);
	if (LocalIncomingDamage > 0.f)
	{
		const float NewHealth = GetHealth() - LocalIncomingDamage;
		SetHealth(FMath::Clamp(NewHealth, 0.f, GetMaxHealth()));
		const bool bFatal = NewHealth <= 0.f;
		if (bFatal)
		{
			// ★ 从 Context 取 ExecCalc/Param 传来的死亡冲量
			const FVector DeathImpulse = UMy_AuraAbilitySystemLibrary::GetDeathImpulse(Props.EffectContextHandle);

			IMy_CombatInterface* CombatInterface = Cast<IMy_CombatInterface>(Props.TargetAvatarActor);
			if (CombatInterface)
			{
				CombatInterface->Die(DeathImpulse);
			}
			SendXPEvent(Props);
		}
		else
		{
			FGameplayTagContainer TagContainer;
			TagContainer.AddTag(FMy_AuraGameplayTags::GetInstance().My_EffectGranted_HitReact);
			Props.TargetASC->TryActivateAbilitiesByTag(TagContainer);

			const FVector Knockback = UMy_AuraAbilitySystemLibrary::GetKnockback(Props.EffectContextHandle);
			if (!Knockback.IsNearlyZero(1.f))
			{
				Props.TargetCharacter->LaunchCharacter(Knockback, true, true);
			}
		}

		const bool bBlock = UMy_AuraAbilitySystemLibrary::IsBlockedHit(Props.EffectContextHandle);
		const bool bCritical = UMy_AuraAbilitySystemLibrary::IsCriticalHit(Props.EffectContextHandle);
		ShowDamageText(Props, LocalIncomingDamage, bBlock, bCritical);

		// 近战（物理）伤害才播飙血：完美闪避 / 完美格挡在 ExecCalc 早退（不产生 IncomingDamage），进不到这里；
		// 普通格挡（玩家按住，×0.2）和教程随机格挡（BlockChance）都真扣血、能进到这里，但 IsBlockedHit = true → 不播飙血
		const FGameplayTag DamageType = UMy_AuraAbilitySystemLibrary::GetDamageType(Props.EffectContextHandle);
		if (!bBlock && DamageType.MatchesTag(FMy_AuraGameplayTags::GetInstance().My_DamageType_Physical) && Props.TargetASC != nullptr)
		{
			const FGameplayTag CueTag = FGameplayTag::RequestGameplayTag(FName("GameplayCue.My_MeleeImpact"));

			FGameplayCueParameters CueParams;
			CueParams.Instigator = Props.SourceCharacter;
			CueParams.EffectCauser = Props.SourceCharacter;
			CueParams.Location = Props.TargetAvatarActor ? Props.TargetAvatarActor->GetActorLocation() : FVector::ZeroVector;
			CueParams.MatchedTagName = CueTag;
			CueParams.OriginalTag = CueTag;

			// Cue 里按 AggregatedSourceTags 里的 Tag 找攻击蒙太奇（SocketTag / ImpactSound）。
			// 每个敌人有自己的 AttackMontage 数组（哥布林单招式 / 巨石恶魔左右手），
			// 用「当前正在播的蒙太奇」反查这次用的是哪个 MontageTag；查不到再退回第一个。
			if (Props.SourceCharacter && Props.SourceCharacter->Implements<UMy_CombatInterface>())
			{
				const UAnimMontage* CurrentMontage = Props.SourceCharacter->GetCurrentMontage();
				const TArray<FMy_TaggedMontage> AttackMontages = IMy_CombatInterface::Execute_GetAttackMontage(Props.SourceCharacter);

				const FMy_TaggedMontage* Matched = nullptr;
				if (CurrentMontage != nullptr)
				{
					Matched = AttackMontages.FindByPredicate(
						[CurrentMontage](const FMy_TaggedMontage& TaggedMontage) { return TaggedMontage.Montage == CurrentMontage; });
				}
				if (Matched == nullptr && AttackMontages.Num() > 0)
				{
					Matched = &AttackMontages[0];
				}
				if (Matched != nullptr)
				{
					CueParams.AggregatedSourceTags.AddTag(Matched->MontageTag);
					CueParams.AggregatedTargetTags.AddTag(Matched->MontageTag);
				}
			}

			Props.TargetASC->ExecuteGameplayCue(CueTag, CueParams);
		}

		if (UMy_AuraAbilitySystemLibrary::IsSuccessfulDebuff(Props.EffectContextHandle))
		{
			Debuff(Props);
		}
	}
}

void UMy_AuraAttributeSet::Debuff(const FMy_EffectProperties& Props)
{
	const FMy_AuraGameplayTags& GameplayTags = FMy_AuraGameplayTags::GetInstance();

	// ① 从【旧】Context 读 ExecCalc 算好的参数
	const FGameplayTag DamageType = UMy_AuraAbilitySystemLibrary::GetDamageType(Props.EffectContextHandle);
	const float DebuffDamage = UMy_AuraAbilitySystemLibrary::GetDebuffDamage(Props.EffectContextHandle);
	const float DebuffDuration = UMy_AuraAbilitySystemLibrary::GetDebuffDuration(Props.EffectContextHandle);
	const float DebuffFrequency = UMy_AuraAbilitySystemLibrary::GetDebuffFrequency(Props.EffectContextHandle);

	// ② 动态造一个 GE
	const FString DebuffName = FString::Printf(TEXT("DynamicDebuff_%s"), *DamageType.ToString());
	UGameplayEffect* Effect = NewObject<UGameplayEffect>(GetTransientPackage(), FName(DebuffName));

	Effect->DurationPolicy = EGameplayEffectDurationType::HasDuration; // ★ 别忘了
	Effect->Period = DebuffFrequency;
	Effect->DurationMagnitude = FScalableFloat(DebuffDuration);
	// ★ 用 Find 而不是 operator[]：
	//   TMap::operator[] 内部是 FindChecked —— Key 不存在时会【断言崩溃】。
	//   虽然上游已经用 IsSuccessfulDebuff 挡了一层，但"触发了 Debuff 却没配映射"
	//   仍然可能出现（比如以后新增了伤害类型但忘了往 DamageToDebuff 加）。
	//   → 找不到就跳过、不造 GE，最多是没特效，不会崩。
	const FGameplayTag* DebuffTagPtr = GameplayTags.DamageToDebuff.Find(DamageType);
	if (DebuffTagPtr == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("[Debuff] 伤害类型 [%s] 没有配对应的 Debuff Tag，跳过"), *DamageType.ToString());
		return;
	}
	// 这一行等价于在 GE 蓝图里配 "Granted Tags"（详见笔记 47.3）
	Effect->InheritableOwnedTagsContainer.AddTag(*DebuffTagPtr);
	// ★★ 新增：应用时不立刻执行，等第一个 Period 过去才开始掉血
	Effect->bExecutePeriodicEffectOnApplication = false;

	// ★★ ③ 按【Debuff 种类】分流：每种 Debuff 的效果不一样
	//
	//   注意判断的是 DebuffTag（效果种类），不是 DamageType（触发原因）。
	//   以后物理伤害想配一个"流血"Debuff，它同样应该掉血 ——
	//   那时只需要在这里加分支，不用动伤害类型那边的逻辑。
	//
	//   当前实现：
	//     My_Debuff.Burn → 每秒掉血（DOT）
	//     其他           → 只挂 Tag，不加任何 Modifier（= 暂时没有数值效果）
	if (DebuffTagPtr->MatchesTagExact(GameplayTags.My_Debuff_Burn))
	{
		// Modifier 指向 IncomingDamage —— 这样飘字/死亡判定全自动复用
		FGameplayModifierInfo ModifierInfo;
		ModifierInfo.Attribute = UMy_AuraAttributeSet::GetIncomingDamageAttribute();
		ModifierInfo.ModifierOp = EGameplayModOp::Additive;
		ModifierInfo.ModifierMagnitude = FScalableFloat(DebuffDamage);
		Effect->Modifiers.Add(ModifierInfo);
	}
	else if (DebuffTagPtr->MatchesTagExact(GameplayTags.My_Debuff_Stun))
	{
		Effect->InheritableOwnedTagsContainer.AddTag(GameplayTags.My_Player_Block_CursorTrace);
		Effect->InheritableOwnedTagsContainer.AddTag(GameplayTags.My_Player_Block_InputHeld);
		Effect->InheritableOwnedTagsContainer.AddTag(GameplayTags.My_Player_Block_InputPressed);
		Effect->InheritableOwnedTagsContainer.AddTag(GameplayTags.My_Player_Block_InputReleased);
	}

	// ④ 造 Context + Spec 并应用
	FGameplayEffectContextHandle Context = Props.SourceASC->MakeEffectContext(); // ← 必需
	Context.AddSourceObject(Props.SourceAvatarActor);
	// （可选）想让 DOT 的 Context 也带上 DamageType，就在这里加：
	// UMy_AuraAbilitySystemLibrary::SetDamageType(Context, DamageType);

	FGameplayEffectSpec Spec(Effect, Context, 1.f); // ★ 栈对象，不用 new
	Props.TargetASC->ApplyGameplayEffectSpecToSelf(Spec);
}

void UMy_AuraAttributeSet::HandleIncomingXP(const FMy_EffectProperties& Props)
{
	const float LocalIncomingXP = GetIncomingXP();
	SetIncomingXP(0.f);

	if (Props.SourceCharacter->Implements<UMy_PlayerInterface>() && Props.SourceCharacter->Implements<UMy_CombatInterface>())
	{
		const int32 CurrentLevel = IMy_CombatInterface::Execute_GetPlayerLevel(Props.SourceCharacter);
		const int32 CurrentXP = IMy_PlayerInterface::Execute_GetXP(Props.SourceCharacter);
		const int32 NewLevel = IMy_PlayerInterface::Execute_FindLevelForXP(Props.SourceCharacter, CurrentXP + LocalIncomingXP);
		const int32 NumLevelUp = NewLevel - CurrentLevel;
		// 如果升级了
		if (NumLevelUp > 0)
		{
			int32 AttributePointReward = 0;
			int32 SpellPointReward = 0;
			for (int i = 0; i < NumLevelUp; i++)
			{
				AttributePointReward += IMy_PlayerInterface::Execute_GetAttributePointReward(Props.SourceCharacter, CurrentLevel+i);
				SpellPointReward += IMy_PlayerInterface::Execute_GetSpellPointReward(Props.SourceCharacter, CurrentLevel+i);
			}
			IMy_PlayerInterface::Execute_AddToPlayerLevel(Props.SourceCharacter, NumLevelUp);
			IMy_PlayerInterface::Execute_AddToAttributePoint(Props.SourceCharacter, AttributePointReward);
			IMy_PlayerInterface::Execute_AddToSpellPoint(Props.SourceCharacter, SpellPointReward);

			//等级变了，但 Secondary GE 里的 MMC 只在应用时求值一次，不会自己重算。
			//重新应用一次（内部会先移除旧的），顺便把 Health / Mana 补满。
			//放帧末执行：此刻还在 XP GE 的执行栈里，不能直接增删 GE。
			IMy_PlayerInterface::Execute_LevelUp(Props.SourceCharacter);

			if (AMyCharacter_Base* Char = Cast<AMyCharacter_Base>(Props.SourceCharacter))
			{
				if (UWorld* World = GetWorld())
				{
					World->GetTimerManager().SetTimerForNextTick(
						FTimerDelegate::CreateUObject(Char, &AMyCharacter_Base::RefreshSecondaryAttributes, true));
				}
			}
		}

		IMy_PlayerInterface::Execute_AddToXP(Props.SourceCharacter, LocalIncomingXP);
	}
}


/*
 * 服务器检查到IncomingDamageAttribute变化后,获取对应变化Actor的PlayerController去实现显示Text
 */
void UMy_AuraAttributeSet::ShowDamageText(const FMy_EffectProperties& Props, float Damage, bool IsBlockedHit, bool IsCriticalHit) const
{
	if (Props.SourceCharacter != Props.TargetCharacter)
	{
		// Source是Player,Target是Enemy
		if (AMy_Aura_Controller* PC = Cast<AMy_Aura_Controller>(Props.SourceCharacter->Controller))
		{
			PC->ClientShowDamageNum(Damage, Props.TargetCharacter, IsBlockedHit, IsCriticalHit);
		}
		// Source是Enemy,Target是Player
		if (AMy_Aura_Controller* PC = Cast<AMy_Aura_Controller>(Props.TargetCharacter->Controller))
		{
			PC->ClientShowDamageNum(Damage, Props.TargetCharacter, IsBlockedHit, IsCriticalHit);
		}
	}
}

void UMy_AuraAttributeSet::SendXPEvent(const FMy_EffectProperties& Props) const
{
	if (Props.TargetCharacter->Implements<UMy_CombatInterface>())
	{
		const int32 TargetLevel = IMy_CombatInterface::Execute_GetPlayerLevel(Props.TargetCharacter);
		const EMy_CharacterClass TargetClass = IMy_CombatInterface::Execute_GetCharacterClass(Props.TargetCharacter);
		const int32 XP = UMy_AuraAbilitySystemLibrary::GetXPRewardForClassAndLevel(Props.TargetCharacter, TargetClass, TargetLevel);

		const FMy_AuraGameplayTags& GameplayTags = FMy_AuraGameplayTags::GetInstance();
		FGameplayEventData EventData;
		EventData.EventTag = GameplayTags.My_Attribute_Meta_IncomingXP;
		EventData.EventMagnitude = XP;
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Props.SourceCharacter, GameplayTags.My_Attribute_Meta_IncomingXP, EventData);
	}
}

void UMy_AuraAttributeSet::SetEffectProperty(const struct FGameplayEffectModCallbackData& Data, FMy_EffectProperties& Props) const
{
	//Source是造成Effect的来源, Target是Effect的对象(是这个ATTributeSet的拥有者)
	//Instigator是发起者为PlayerState(ASC在上面)
	//Effectcurser是原因为AuraCharacter

	//1.Source部分
	Props.EffectContextHandle = Data.EffectSpec.GetContext();
	Props.SourceASC = Props.EffectContextHandle.GetOriginalInstigatorAbilitySystemComponent();

	if (IsValid(Props.SourceASC) && Props.SourceASC->AbilityActorInfo.IsValid() && Props.SourceASC->AbilityActorInfo->AvatarActor.IsValid())
	{
		Props.SourceAvatarActor = Props.SourceASC->AbilityActorInfo->AvatarActor.Get();

		Props.SourceController = Props.SourceASC->AbilityActorInfo->PlayerController.Get();
		//避免PlayerController.Get()是空
		if (Props.SourceController == nullptr && Props.SourceAvatarActor != nullptr)
		{
			if (const APawn* Pawn = Cast<APawn>(Props.SourceAvatarActor))
			{
				Props.SourceController = Pawn->GetController();
			}
		}
		if (Props.SourceController)
		{
			Props.SourceCharacter = Cast<ACharacter>(Props.SourceController->GetPawn());
		}
	}

	//2.Target部分
	if (Data.Target.AbilityActorInfo.IsValid() && Data.Target.AbilityActorInfo->AvatarActor.IsValid())
	{
		Props.TargetAvatarActor = Data.Target.AbilityActorInfo->AvatarActor.Get();
		Props.TargetController = Data.Target.AbilityActorInfo->PlayerController.Get();

		Props.TargetCharacter = Cast<ACharacter>(Props.TargetAvatarActor);
		Props.TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Props.TargetAvatarActor);
	}
}


void UMy_AuraAttributeSet::OnRep_Health(const FGameplayAttributeData& OldHealth) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, Health, OldHealth);
	const_cast<UMy_AuraAttributeSet*>(this)->SetHealth(FMath::Min(GetHealth(), GetMaxHealth()));
}

void UMy_AuraAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, MaxHealth, OldMaxHealth);
}

void UMy_AuraAttributeSet::OnRep_Mana(const FGameplayAttributeData& OldMana) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, Mana, OldMana);
	//只在真的超出上限时才写回。GetMana()读的是CurrentValue（含聚合器修饰），
	//无条件SetMana会把聚合器上的临时修饰固化进Base
	if (GetMana() > GetMaxMana())
	{
		const_cast<UMy_AuraAttributeSet*>(this)->SetMana(GetMaxMana());
	}
}

void UMy_AuraAttributeSet::OnRep_MaxMana(const FGameplayAttributeData& OldMaxMana) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, MaxMana, OldMaxMana);
}

void UMy_AuraAttributeSet::OnRep_Strength(const FGameplayAttributeData& OldStrength) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, Strength, OldStrength);
}

void UMy_AuraAttributeSet::OnRep_Intelligence(const FGameplayAttributeData& OldIntelligence) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, Intelligence, OldIntelligence);
}

void UMy_AuraAttributeSet::OnRep_Resilience(const FGameplayAttributeData& OldResilience) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, Resilience, OldResilience);
}

void UMy_AuraAttributeSet::OnRep_VIgor(const FGameplayAttributeData& OldVIgor) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, VIgor, OldVIgor);
}

void UMy_AuraAttributeSet::OnRep_Armor(const FGameplayAttributeData& OldArmor) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, Armor, OldArmor);
}

void UMy_AuraAttributeSet::OnRep_ArmorPenetration(const FGameplayAttributeData& OldArmorPenetration) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, ArmorPenetration, OldArmorPenetration);
}

void UMy_AuraAttributeSet::OnRep_BlockChance(const FGameplayAttributeData& OldBlockChance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, BlockChance, OldBlockChance);
}

void UMy_AuraAttributeSet::OnRep_CriticalHitResistance(const FGameplayAttributeData& OldCriticalHitResistance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, CriticalHitResistance, OldCriticalHitResistance);
}

void UMy_AuraAttributeSet::OnRep_CriticalHitChance(const FGameplayAttributeData& OldCriticalHitChance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, CriticalHitChance, OldCriticalHitChance);
}

void UMy_AuraAttributeSet::OnRep_CriticalHitDamage(const FGameplayAttributeData& OldCriticalHitDamage) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, CriticalHitDamage, OldCriticalHitDamage);
}

void UMy_AuraAttributeSet::OnRep_HealthRegeneration(const FGameplayAttributeData& OldHealthRegeneration) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, HealthRegeneration, OldHealthRegeneration);
}

void UMy_AuraAttributeSet::OnRep_ManaRegeneration(const FGameplayAttributeData& OldManaRegeneration) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, ManaRegeneration, OldManaRegeneration);
}

void UMy_AuraAttributeSet::OnRep_FireResistance(const FGameplayAttributeData& OldFireResistance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, FireResistance, OldFireResistance);
}

void UMy_AuraAttributeSet::OnRep_LightingResistance(const FGameplayAttributeData& OldLightingResistance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, LightingResistance, OldLightingResistance);
}

void UMy_AuraAttributeSet::OnRep_ArcaneResistance(const FGameplayAttributeData& OldArcaneResistance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, ArcaneResistance, OldArcaneResistance);
}

void UMy_AuraAttributeSet::OnRep_PhysicalResistance(const FGameplayAttributeData& OldPhysicalResistance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UMy_AuraAttributeSet, PhysicalResistance, OldPhysicalResistance);
}
