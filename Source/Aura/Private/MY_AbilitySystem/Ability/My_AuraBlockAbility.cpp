// Copyright ABiao

#include "Aura/Public/My_AbilitySystem/Ability/My_AuraBlockAbility.h"

#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Abilities/Tasks/AbilityTask_WaitInputRelease.h"
#include "Aura/Public/My_AbilitySystem/My_AuraAbilitySystemComponent.h"
#include "Animation/AnimMontage.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"
#include "My_AuraGamePlayTags_Singleton.h"

UMy_AuraBlockAbility::UMy_AuraBlockAbility()
{
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	/* 激活期间 Blocking 一直在身上：按住/点按延迟结束期间再按不会被重入（蓝图 ActivationOwnedTags 挂的 My_State.Blocking） */
	ActivationBlockedTags.AddTag(FMy_AuraGameplayTags::GetInstance().My_State_Blocking);
}

void UMy_AuraBlockAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	/* 不调 Super::ActivateAbility：基类 else 分支在没蓝图事件时会自己 Commit 一次（同闪避的双 Commit 坑） */
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	if (GetWorld() == nullptr)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	// 格挡期间站定：激活瞬间清掉残余速度（输入侧在 AMy_Aura_Controller 里按 My_State.Blocking 挡）
	if (ACharacter* Character = Cast<ACharacter>(GetAvatarActorFromActorInfo()))
	{
		Character->GetCharacterMovement()->StopMovementImmediately();
	}

	// 完美格挡窗口不在这里挂：由蒙太奇上的 My_AnimNotifyState_ParryWindow 在「手伸出去」那一帧开窗
	// 完美格挡事件：ExecCalc 在 ParryWindow 分支发来，本地播 Cue（不走多播，位置用本地角色算）
	bPerfectBlockTriggered = false;
	UAbilityTask_WaitGameplayEvent* PerfectBlockTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, FMy_AuraGameplayTags::GetInstance().My_Event_PerfectBlock, nullptr, true, true);
	PerfectBlockTask->EventReceived.AddDynamic(this, &UMy_AuraBlockAbility::OnPerfectBlockEvent);
	PerfectBlockTask->ReadyForActivation();

	// 格挡蒙太奇：不接回调（循环 / 停最后一帧都不会「播完」），EndAbility 时由任务停掉
	if (BlockMontage != nullptr)
	{
		UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, BlockMontage, BlockMontagePlayRate, NAME_None, true);
		MontageTask->ReadyForActivation();
	}

	// 松开输入 → EndAbility
	UAbilityTask_WaitInputRelease* ReleaseTask = UAbilityTask_WaitInputRelease::WaitInputRelease(this, false);
	ReleaseTask->OnRelease.AddDynamic(this, &UMy_AuraBlockAbility::OnInputReleased);
	ReleaseTask->ReadyForActivation();
}

void UMy_AuraBlockAbility::OnInputReleased(float TimeHeld)
{
	/* 点按也至少把「抬手→往外弹」这段播完，不立刻硬切（否则手没抬起来就收招） */
	if (TimeHeld < MinHoldTime)
	{
		if (UWorld* World = GetWorld())
		{
			World->GetTimerManager().SetTimer(MinHoldTimer, this, &UMy_AuraBlockAbility::FinishBlock, MinHoldTime - TimeHeld, false);
		}
		return;
	}
	FinishBlock();
}

void UMy_AuraBlockAbility::FinishBlock()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

/* 完美格挡：ExecCalc 发来 My_Event.PerfectBlock。一次格挡只播一次 —— 多段攻击可能连续命中。
 * 本机操控（主机自己 / 客户端收到 RPC 重放事件后）：用本地位置本地播，不走多播；
 * 服务器上、操控者在客户端：只通知拥有者，让它用自己的本地位置播 */
void UMy_AuraBlockAbility::OnPerfectBlockEvent(FGameplayEventData Payload)
{
	if (bPerfectBlockTriggered) return;
	bPerfectBlockTriggered = true;

	if (!PerfectBlockCueTag.IsValid()) return;

	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	if (ASC == nullptr) return;

	AActor* Attacker = const_cast<AActor*>(Payload.Instigator.Get());
	AActor* Player = GetAvatarActorFromActorInfo();

	FGameplayCueParameters CueParams;
	if (Attacker != nullptr && Player != nullptr)
	{
		CueParams.Location = (Attacker->GetActorLocation() + Player->GetActorLocation()) * 0.5f;
	}
	CueParams.Instigator = Attacker;
	CueParams.EffectCauser = Attacker;
	CueParams.MatchedTagName = PerfectBlockCueTag;
	CueParams.OriginalTag = PerfectBlockCueTag;

	if (GetActorInfo().IsLocallyControlled())
	{
		ASC->InvokeGameplayCueEvent(PerfectBlockCueTag, EGameplayCueEvent::Executed, CueParams);
		return;
	}

	if (K2_HasAuthority())
	{
		if (UMy_AuraAbilitySystemComponent* MyASC = Cast<UMy_AuraAbilitySystemComponent>(ASC))
		{
			MyASC->Client_NotifyPerfectBlock(Attacker);
		}
	}
}


void UMy_AuraBlockAbility::RemoveParryWindow()
{
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo())
	{
		ASC->RemoveLooseGameplayTag(FMy_AuraGameplayTags::GetInstance().My_State_ParryWindow);
	}
}

void UMy_AuraBlockAbility::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(MinHoldTimer);
	}
	RemoveParryWindow();

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}
