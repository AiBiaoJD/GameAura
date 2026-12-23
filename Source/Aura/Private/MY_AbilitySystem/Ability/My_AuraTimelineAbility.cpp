// Copyright ABiao

#include "Aura/Public/My_AbilitySystem/Ability/My_AuraTimelineAbility.h"

#include "AbilitySystemComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

UMy_AuraTimelineAbility::UMy_AuraTimelineAbility()
{
	// 时间轴状态（Timer / 委托句柄）都在实例上，必须每角色一份实例
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UMy_AuraTimelineAbility::StartTimeline()
{
	UWorld* World = GetWorld();
	if (World == nullptr) return;

	FTimerManager& TimerManager = World->GetTimerManager();
	// 前摇为 0：当场生效，别等下一帧的 Timer（闪避无敌帧要「按下即生效」）
	if (StartupTime > 0.f)
	{
		TimerManager.SetTimer(ActiveBeginTimer, this, &UMy_AuraTimelineAbility::HandleActiveBegin, StartupTime, false);
	}
	else
	{
		HandleActiveBegin();
	}
	TimerManager.SetTimer(CancelWindowTimer, this, &UMy_AuraTimelineAbility::HandleCancelWindowOpen, CancelWindowTime, false);
	TimerManager.SetTimer(EndTimer, this, &UMy_AuraTimelineAbility::HandleTimelineFinished, GetTotalTimelineTime(), false);
}

void UMy_AuraTimelineAbility::FinishTimeline(bool bWasCancelled)
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, bWasCancelled);
}

void UMy_AuraTimelineAbility::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	StopTimeline();
	OnTimelineCleanup();

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

/* 清 Timer + 移除让位监听。
 * Timer 必须清：被提前打断后如果不清，Startup 那个 Timer 到点还会触发 OnActiveBegin（白送无敌帧） */
void UMy_AuraTimelineAbility::StopTimeline()
{
	if (UWorld* World = GetWorld())
	{
		FTimerManager& TimerManager = World->GetTimerManager();
		TimerManager.ClearTimer(ActiveBeginTimer);
		TimerManager.ClearTimer(CancelWindowTimer);
		TimerManager.ClearTimer(EndTimer);
	}

	if (AbilityActivatedHandle.IsValid())
	{
		if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo())
		{
			ASC->AbilityActivatedCallbacks.Remove(AbilityActivatedHandle);
		}
		AbilityActivatedHandle.Reset();
	}
}

void UMy_AuraTimelineAbility::HandleActiveBegin()
{
	OnActiveBegin();
}

/* 到达 IASA 时间点：
 *   ① 放开 BlockAbilitiesWithTag —— 别的技能现在可以激活了
 *   ② 挂 AbilityActivatedCallbacks —— 一旦真有技能激活，本技能立刻让位结束 */
void UMy_AuraTimelineAbility::HandleCancelWindowOpen()
{
	SetShouldBlockOtherAbilities(false);

	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo())
	{
		AbilityActivatedHandle = ASC->AbilityActivatedCallbacks.AddUObject(this, &UMy_AuraTimelineAbility::HandleOtherAbilityActivated);
	}

	OnCancelWindowOpen();
}

void UMy_AuraTimelineAbility::HandleOtherAbilityActivated(UGameplayAbility* ActivatedAbility)
{
	if (ActivatedAbility == this) return;

	// 别的技能已经接上了，后摇没必要再演完
	FinishTimeline(true);
}

void UMy_AuraTimelineAbility::HandleTimelineFinished()
{
	FinishTimeline(false);
}
