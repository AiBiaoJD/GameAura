// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "My_Character/Enemy_Characte.h"
#include "Enemy_BossCharacter.generated.h"

/**
 * Boss 角色（Demon 等巨型敌人）
 * 在 AEnemy_Characte 基础上补三件事：
 *   1. Threat 表：按伤害累积选目标（联机双人时打得多的人优先被追）
 *   2. 切目标预警：新目标仇恨明显超过当前目标后，先等 TargetSwitchWindup 秒再换（转身预警）
 *   3. ResetBoss：玩家死亡重生时清仇恨 / 清发怒 / 回满血 / 回出生点
 * 出招调度不在这里：见 UMy_BossCombatComponent
 */
UCLASS()
class AURA_API AEnemy_BossCharacter : public AEnemy_Characte
{
	GENERATED_BODY()

public:
	AEnemy_BossCharacter();

	/** 记仇恨（HandleIncomingDamage 里按伤害调用） */
	void AddThreat(AActor* Source, float Amount);

	/** 当前该打谁：最高仇恨者；换人前先等 TargetSwitchWindup 秒。
	 *  没人记过仇（开战前 / 单机还没打中过 Boss）→ 回退到 CombatTarget（AI 感知设的目标） */
	UFUNCTION(BlueprintCallable, Category = "My_Character|Boss")
	AActor* GetThreatTarget();

	/** 玩家死亡重生时调用：清仇恨 / 清发怒 / 回满血 / 回出生点 */
	UFUNCTION(BlueprintCallable, Category = "My_Character|Boss")
	void ResetBoss();

	/** 出生点（ResetBoss 回去的位置，BeginPlay 时记录） */
	UPROPERTY(BlueprintReadOnly, Category = "My_Character|Boss")
	FVector SpawnLocation = FVector::ZeroVector;

protected:
	virtual void BeginPlay() override;

	/** 换目标预警时间（秒） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Character|Boss", meta = (ToolTip = "切换仇恨目标前的转身预警时间（秒）"))
	float TargetSwitchWindup = 0.5f;

	/** 仇恨切换倍率：新目标要超过当前目标这个倍数才考虑换（1.1 = 高 10%） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Character|Boss", meta = (ToolTip = "新目标仇恨需超过当前目标的倍数才切换"))
	float ThreatSwitchRatio = 1.1f;

private:
	TMap<TWeakObjectPtr<AActor>, float> ThreatTable;
	TWeakObjectPtr<AActor> CurrentThreatTarget;
	TWeakObjectPtr<AActor> PendingThreatTarget;
	float PendingTargetStartTime = 0.f;
};
