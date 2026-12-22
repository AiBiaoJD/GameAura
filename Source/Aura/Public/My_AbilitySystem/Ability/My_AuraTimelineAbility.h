// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "Engine/TimerHandle.h"
#include "Aura/Public/My_AbilitySystem/Ability/My_AuraGameplayAbilityBase.h"
#include "My_AuraTimelineAbility.generated.h"

/*
 * 带时间轴的战斗技能基类
 *
 * 时间轴：Startup（前摇）→ Active（生效段）→ Recovery（后摇），总长 = 三者之和
 *
 *   激活后调 StartTimeline()：
 *     Startup 结束              → OnActiveBegin()        子类在这里让效果生效（闪避：挂无敌帧）
 *     CancelWindowTime 到点     → 放开 BlockAbilitiesWithTag（IASA），开始监听"别的技能激活"
 *     Startup+Active+Recovery   → 自动结束（子类也可以提前 FinishTimeline，比如蒙太奇播完）
 *
 *   IASA 由基类统一实现，子类不用管：
 *     到点 SetShouldBlockOtherAbilities(false) → 别的技能能激活了；
 *     真激活时 AbilityActivatedCallbacks 回调 → 本技能让位 EndAbility
 *
 *   子类只关心三件事：填时间、在 OnActiveBegin 里让效果生效、在 OnTimelineCleanup 里收尾
 */
UCLASS(Abstract)
class AURA_API UMy_AuraTimelineAbility : public UMy_AuraGameplayAbilityBase
{
	GENERATED_BODY()

public:
	UMy_AuraTimelineAbility();

protected:
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

	/* ---- 时间轴（秒）---- */

	/** Startup：前摇，效果还没生效 */
	UPROPERTY(EditDefaultsOnly, Category = "My_Ability|Timeline")
	float StartupTime = 0.10f;

	/** Active：生效段（闪避：无敌帧 + 位移；火球：蓄力到出手） */
	UPROPERTY(EditDefaultsOnly, Category = "My_Ability|Timeline")
	float ActiveTime = 0.30f;

	/** Recovery：后摇，IASA 后可以被别的技能接走 */
	UPROPERTY(EditDefaultsOnly, Category = "My_Ability|Timeline")
	float RecoveryTime = 0.20f;

	/** IASA：从激活起算，过了这一刻放开封锁、允许被别的技能取消。
	 *  必须 >= Startup + Active，否则效果还没结束就能被接走 */
	UPROPERTY(EditDefaultsOnly, Category = "My_Ability|Timeline")
	float CancelWindowTime = 0.42f;

	/** 起时间轴（CommitAbility 成功后调）：设 Timer + 总长兜底结束 */
	void StartTimeline();

	/** 时间轴总长 */
	float GetTotalTimelineTime() const { return StartupTime + ActiveTime + RecoveryTime; }

	/** 子类提前结束时间轴（蒙太奇播完 / 被打断） */
	void FinishTimeline(bool bWasCancelled = false);

	/* ---- 子类钩子 ---- */

	/** Startup 结束 → Active 开始：在这里让效果生效 */
	virtual void OnActiveBegin() {}

	/** IASA 到点（基类已放开封锁、挂好让位监听） */
	virtual void OnCancelWindowOpen() {}

	/** EndAbility 清理（摘 GE / 停特效），基类已清 Timer 并移除了让位监听 */
	virtual void OnTimelineCleanup() {}

private:
	void HandleActiveBegin();
	void HandleCancelWindowOpen();
	void HandleOtherAbilityActivated(UGameplayAbility* ActivatedAbility);
	void HandleTimelineFinished();

	void StopTimeline();

	FTimerHandle ActiveBeginTimer;
	FTimerHandle CancelWindowTimer;
	FTimerHandle EndTimer;
	FDelegateHandle AbilityActivatedHandle;
};
