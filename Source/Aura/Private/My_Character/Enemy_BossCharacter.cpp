// Copyright ABiao

#include "My_Character/Enemy_BossCharacter.h"

#include "AbilitySystemComponent.h"
#include "Engine/World.h"
#include "My_AuraGamePlayTags_Singleton.h"
#include "My_AbilitySystem/My_AuraAttributeSet.h"
#include "My_AbilitySystem/Ability/My_BossCombatComponent.h"
#include "My_Interraction/My_Enemy_Interface.h"

AEnemy_BossCharacter::AEnemy_BossCharacter()
{
}

void AEnemy_BossCharacter::BeginPlay()
{
	Super::BeginPlay();
	SpawnLocation = GetActorLocation();
}

void AEnemy_BossCharacter::AddThreat(AActor* Source, float Amount)
{
	if (Source == nullptr || Amount <= 0.f)
	{
		return;
	}
	float& Threat = ThreatTable.FindOrAdd(Source);
	Threat += Amount;
}

AActor* AEnemy_BossCharacter::GetThreatTarget()
{
	// 清掉已销毁的旧条目，找最高仇恨
	AActor* TopTarget = nullptr;
	float TopThreat = 0.f;
	for (auto It = ThreatTable.CreateIterator(); It; ++It)
	{
		if (!It.Key().IsValid())
		{
			It.RemoveCurrent();
			continue;
		}
		if (It.Value() > TopThreat)
		{
			TopThreat = It.Value();
			TopTarget = It.Key().Get();
		}
	}
	if (TopTarget == nullptr)
	{
		// 还没人记仇（开战前 / 单机还没打中过 Boss）→ 回退到 CombatTarget（AI 感知设的目标）
		return IMy_Enemy_Interface::Execute_GetCombatTarget(this);
	}

	AActor* Current = CurrentThreatTarget.Get();
	if (Current == nullptr || Current == TopTarget)
	{
		// 没目标 / 目标没变：直接锁定
		CurrentThreatTarget = TopTarget;
		PendingThreatTarget = nullptr;
		return TopTarget;
	}

	// 新目标要明显超过当前目标才考虑换（避免两人伤害接近时来回抖）
	const float* CurrentThreat = ThreatTable.Find(Current);
	if (CurrentThreat != nullptr && TopThreat < *CurrentThreat * ThreatSwitchRatio)
	{
		PendingThreatTarget = nullptr;
		return Current;
	}

	// 切目标预警：先继续打旧目标，倒计时到了再换
	if (PendingThreatTarget.Get() != TopTarget)
	{
		PendingThreatTarget = TopTarget;
		PendingTargetStartTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
		return Current;
	}
	const float Now = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	if (Now - PendingTargetStartTime >= TargetSwitchWindup)
	{
		CurrentThreatTarget = TopTarget;
		PendingThreatTarget = nullptr;
		return TopTarget;
	}
	return Current;
}

void AEnemy_BossCharacter::ResetBoss()
{
	ThreatTable.Empty();
	CurrentThreatTarget = nullptr;
	PendingThreatTarget = nullptr;
	bEnrageTriggered = false;

	// 招式冷却也一起清掉（调度器组件）
	if (UMy_BossCombatComponent* CombatComponent = FindComponentByClass<UMy_BossCombatComponent>())
	{
		CombatComponent->ResetMoves();
	}

	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		ASC->RemoveLooseGameplayTag(FMy_AuraGameplayTags::GetInstance().My_State_Enraged);
		// GetSet 只返回 const 指针，SetHealth 不是 const 方法
		if (UMy_AuraAttributeSet* BossAttributeSet = const_cast<UMy_AuraAttributeSet*>(ASC->GetSet<UMy_AuraAttributeSet>()))
		{
			BossAttributeSet->SetHealth(BossAttributeSet->GetMaxHealth());
		}
	}
	SetActorLocation(SpawnLocation);
}
