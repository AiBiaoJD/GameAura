// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "Engine/TimerHandle.h"
#include "Aura/Public/My_AbilitySystem/Ability/My_AuraGameplayAbilityBase.h"
#include "My_AuraBlockAbility.generated.h"

class UAnimMontage;

/*
 * 格挡（Hold-to-Block / Guard State）
 *
 * 激活 ：CommitAbility → 播 BlockMontage（循环 / 停最后一帧）
 * 窗口 ：完美格挡窗口由蒙太奇上的 My_AnimNotifyState_ParryWindow 开关（NotifyBegin 挂 My_State.ParryWindow，NotifyEnd 摘）
 * 维持 ：ActivationOwnedTags = My_State.Blocking（蓝图 Class Defaults 配），按住期间一直挂着
 * 结束 ：松开输入（WaitInputRelease）→ EndAbility → 清 Timer / 摘 ParryWindow / 停蒙太奇
 * 判定 ：My_ExeCalc_Damage 看 Blocking + ParryWindow 分「完美格挡 / 普通格挡」
 * 联机 ：LocalPredicted + InstancedPerActor
 */
UCLASS()
class AURA_API UMy_AuraBlockAbility : public UMy_AuraGameplayAbilityBase
{
	GENERATED_BODY()

public:
	UMy_AuraBlockAbility();

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

	/** 格挡蒙太奇播放速率：整条蒙太奇倍速（2.5 = 快 2.5 倍）。
	 *  注意会等比缩放 NotifyState 的窗口时长：窗口实际秒数 = 帧号 / 30 / PlayRate */
	UPROPERTY(EditDefaultsOnly, Category = "My_Ability|Block")
	float BlockMontagePlayRate = 2.f;

	/** 最小按住时间（秒）：点按松手后延迟到满这个时长才 EndAbility（避免抬手动画被硬切）。
	 *  只决定「松手后何时结束」，不影响弹反窗口本身（窗口由蒙太奇上的 My_AnimNotifyState_ParryWindow 控制）。
	 *  点按也要能覆盖整个窗口，所以必须 ≥ 窗口结束时间：窗口结束帧 / 30 / BlockMontagePlayRate
	 *  （例：窗口 17→32 帧 @PlayRate 2.5 → 32/30/2.5 ≈ 0.427s，要设 0.45 以上；设得比窗口开始还短，点按就弹不出完美） */
	UPROPERTY(EditDefaultsOnly, Category = "My_Ability|Block")
	float MinHoldTime = 0.4f;

	/** 格挡循环蒙太奇（循环动画，或关掉 Auto Blend Out 停在最后一帧的一次性动画） */
	UPROPERTY(EditDefaultsOnly, Category = "My_Ability|Block")
	TObjectPtr<UAnimMontage> BlockMontage;

	/** 完美格挡 Cue：弹反窗口内挡掉一次伤害时触发（本地播，不广播）；留空不触发。
	 *  Cue 参数：Location = 攻击者与玩家中点，Instigator = 攻击者 */
	UPROPERTY(EditDefaultsOnly, Category = "My_Ability|Block|Cue")
	FGameplayTag PerfectBlockCueTag;

	UFUNCTION()
	void OnInputReleased(float TimeHeld);

	/** 完美格挡事件（ExecCalc 在 ParryWindow 分支发来的 My_Event.PerfectBlock） */
	UFUNCTION()
	void OnPerfectBlockEvent(FGameplayEventData Payload);

	void FinishBlock();
	/** 兜底：蒙太奇被打断时 NotifyEnd 不一定触发，EndAbility 里再摘一次 */
	void RemoveParryWindow();

private:
	FTimerHandle MinHoldTimer;
	/* 一次格挡只播一次完美格挡 Cue（多段攻击可能连续命中） */
	bool bPerfectBlockTriggered = false;
};
