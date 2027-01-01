// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "My_Character/MyCharacter_Base.h"
#include "My_Interraction/My_Enemy_Interface.h"
#include "My_Interraction/My_HighlightInterface.h"
#include "My_UI/WidgetController/My_OverlayWidgetController.h"
#include "Enemy_Characte.generated.h"

class UBehaviorTree;
class AMy_AuraAIController;

/**
 *
 */
UCLASS()
class AURA_API AEnemy_Characte : public AMyCharacter_Base, public IMy_Enemy_Interface, public IMy_HighlightInterface
{
	GENERATED_BODY()

public:
	AEnemy_Characte();
	virtual void PossessedBy(AController* NewController) override;

	/** Highlight interface **/
	virtual void HighlightActor() override;
	virtual void UnHighlightActor() override;
	/** end Highlight interface **/

	/** Combat interface **/
	virtual int32 GetPlayerLevel_Implementation() override;
	virtual void Die(const FVector& DeathImpulse) override;
	virtual void SetCombatTarget_Implementation(AActor* InCombatTarget) override;
	virtual AActor* GetCombatTarget_Implementation() override;
	/** end Combat interface **/


	UPROPERTY(BlueprintAssignable)
	FMy_OnAttributeChangedSignature OnHealthChanged;

	UPROPERTY(BlueprintAssignable)
	FMy_OnAttributeChangedSignature OnMaxHealthChanged;

	void HitReatTagChanged(const FGameplayTag Tag, int32 NewCount);
	virtual void StunTagChanged(const FGameplayTag CallBackTag, int32 NewCount) override;

	// 客户端靠复制的 bIsStunned 触发：本地停掉正在播的蒙太奇
	virtual void OnRep_Stunned() override;

	UPROPERTY(BlueprintReadOnly, Category = "My_Character|Enemy|Combat", meta = (ToolTip = "【仅敌人】运行时受击状态，不用手改。"))
	bool bHitReacting = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Character|Enemy|Combat", meta = (ToolTip = "【仅敌人】被完美格挡时是否吃受击硬直。Boss 取消勾选：弹反只免伤、不打断连招。"))
	bool bStaggerOnParry = true;

	// ===== Boss 用（普通小怪保持默认即可）=====

	/** 【仅 Boss】血量降到 EnrageHealthPercent 时自动激活 My_Abilities.Boss.Enrage 进入 Phase 2 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Character|Enemy|Boss", meta = (ToolTip = "【仅 Boss】血量降到阈值时自动发怒（激活 My_Abilities.Boss.Enrage）"))
	bool bCanEnrage = false;

	/** 【仅 Boss】发怒血量阈值（占最大血量比例，0.5 = 50%） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Character|Enemy|Boss", meta = (ToolTip = "【仅 Boss】发怒血量比例阈值"))
	float EnrageHealthPercent = 0.5f;

	/** 削韧阈值：这次伤害的 PoiseDamage >= 阈值才触发 HitReact（0 = 任何伤害都硬直，小怪默认行为不变） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Character|Enemy|Boss", meta = (ToolTip = "削韧阈值：PoiseDamage >= 这个值才被打断（0 = 任何伤害都硬直）"))
	float PoiseThreshold = 0.f;

	/** 发怒后（My_State.Enraged）的削韧阈值：更高 = Hyper Armor，轻攻击打不断（弹反/蓄力/超载仍可打断） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Character|Enemy|Boss", meta = (ToolTip = "发怒后的削韧阈值（Hyper Armor）：更高更难打断"))
	float EnragedPoiseThreshold = 30.f;

	/** 运行时：发怒只触发一次（ResetBoss 里清掉） */
	UPROPERTY(BlueprintReadOnly, Category = "My_Character|Enemy|Boss")
	bool bEnrageTriggered = false;

	/** 削韧判定：发怒后（My_State.Enraged）用 EnragedPoiseThreshold，否则用 PoiseThreshold */
	bool CanBeInterruptedByPoise(float PoiseDamage) const;



	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Character|Enemy|Combat", meta = (ToolTip = "【仅敌人】死亡后尸体存在时长（秒）。"))
	float LifeSpan = 5.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Character|Enemy|Combat", meta = (ToolTip = "【仅敌人】AI 判定「已进入攻击范围」的距离。"))
	float CombatDistance = 100.f;

protected:
	virtual void BeginPlay() override;
	// 蓝图子类可能把 BodyInstance 整体快照下来，构造函数对 CDO 的设置不会跟过来，
	// 这里在实例初始化后强制再设一次碰撞响应
	virtual void PostInitializeComponents() override;

	// 停掉正在播放的蒙太奇（服务器 StunTagChanged / 客户端 OnRep_Stunned 共用）
	void StopStunMontages();
	virtual void My_InitAbilityActorInfo() override;
	virtual void InitializeDefaultAttribute() const;

	/* 服务器：死亡时按掉落表 roll 并生成掉落物（表里没配这只怪就什么都不做） */
	void SpawnLoot();


	//只关心检查敌人Level在服务器上,不需要Replied
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Character|Enemy|Class", meta = (ToolTip = "【仅敌人】敌人等级。技能等级和属性曲线都按它缩放。"))
	int32 Level = 1;


	/*
	 * 敌人的血量UI 和 血量WidgetController设置
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UWidgetComponent> HealthBar;


	/*
	 * AI
	 */
	UPROPERTY(EditAnywhere, Category = "My_Character|Enemy|AI", meta = (ToolTip = "【仅敌人】PossessedBy 时启动的行为树。"))
	TObjectPtr<UBehaviorTree> BehaviorTree;

	UPROPERTY()
	TObjectPtr<AMy_AuraAIController> AuraAIController;

	UPROPERTY(BlueprintReadWrite, Category = "My_Character|Enemy|Combat", meta = (ToolTip = "【仅敌人】运行时记录的战斗目标，不用手改。"))
	TObjectPtr<AActor> CombatTarget;
};
