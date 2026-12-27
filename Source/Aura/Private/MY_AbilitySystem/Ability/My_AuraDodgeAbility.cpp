// Copyright ABiao


#include "Aura/Public/My_AbilitySystem/Ability/My_AuraDodgeAbility.h"

#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Animation/AnimMontage.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "Aura/Public/My_AbilitySystem/My_AuraAbilitySystemComponent.h"
#include "My_AuraGamePlayTags_Singleton.h"

UMy_AuraDodgeAbility::UMy_AuraDodgeAbility()
{
	// 联机：本地先预测，服务器再确认（InstancedPerActor 在基类构造函数里设）
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;

	// 输入缓冲：按下瞬间放不出来时先记 0.15s，能放出来就补发
	bEnableInputBuffer = true;

	/*
	 * 这里不能读 FMy_AuraGameplayTags::GetInstance() 配 Tag：
	 * native tag 在 UMy_AuraAssetManager::StartInitialLoading 才初始化，晚于 CDO 构造，
	 * 构造里拿到的全是空 Tag，AddTag 无效。
	 * 闪避的 State / Cancel / Block Tag 统一在 My_GA_Dodge 蓝图的 Class Defaults 里配。
	 */
}

void UMy_AuraDodgeAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	/* 这里【不能】调 Super::ActivateAbility：
	 * 基类 UGameplayAbility::ActivateAbility 在蓝图没有实现 ActivateAbility 事件时（else 分支）
	 * 会自己调一次 CommitAbility（GameplayAbility.cpp:748）。我要是再调一次，冷却就被提交两遍：
	 * 基类刚挂上 0.8s 冷却，我的 CheckCooldown 立刻失败 → EndAbility，位移和无敌帧全都不执行。
	 * 冷却 / 消耗统一由下面这一次 CommitAbility 负责（闪避没有蓝耗，Cost GE 留空）。 */
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	if (GetWorld() == nullptr || GetAvatarActorFromActorInfo() == nullptr)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	// 表现：起手 Cue（Tag 没配就跳过）
	if (DodgeCueTag.IsValid())
	{
		if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo())
		{
			ASC->ExecuteGameplayCue(DodgeCueTag);
		}
	}

	// 每次闪避重置"完美闪避已触发"（InstancedPerActor 实例会被复用）
	bPerfectDodgeTriggered = false;

	// 位移：先定方向，再按有没有 Montage 分两条路
	const FVector Direction = GetDodgeDirection();
	DodgeStartLocation = GetAvatarActorFromActorInfo()->GetActorLocation();
	DodgeDirection = Direction;
	ApplyDisplacement(Direction);

	// 时间轴：基类起 Timer（Startup 结束开 i-frame、CancelWindowTime 放开封锁、总长到点兜底结束）
	StartTimeline();

	// 完美闪避：伤害结算在无敌帧早退时会发 My_Event.PerfectDodge，这里等着接（一次闪避只接一次）
	UAbilityTask_WaitGameplayEvent* PerfectDodgeTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, FMy_AuraGameplayTags::GetInstance().My_Event_PerfectDodge, nullptr, true, true);
	PerfectDodgeTask->EventReceived.AddDynamic(this, &UMy_AuraDodgeAbility::OnPerfectDodgeEvent);
	PerfectDodgeTask->ReadyForActivation();

	// 蒙太奇：播完 / 被打断时提前结束时间轴（总长兜底由基类 Timer 负责）
	if (DodgeMontage != nullptr)
	{
		UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, DodgeMontage, 1.f, NAME_None, true);
		MontageTask->OnCompleted.AddDynamic(this, &UMy_AuraDodgeAbility::OnMontageCompleted);
		MontageTask->OnInterrupted.AddDynamic(this, &UMy_AuraDodgeAbility::OnMontageInterrupted);
		MontageTask->OnCancelled.AddDynamic(this, &UMy_AuraDodgeAbility::OnMontageInterrupted);
		MontageTask->ReadyForActivation();
	}
}

/* Startup 结束 → 进入 Active：开无敌帧
 * GE 的 Duration 按 ActiveTime 覆盖，所以它自己会在 Active 结束那一刻到期，不用再定时摘 */
void UMy_AuraDodgeAbility::OnActiveBegin()
{
	ApplyInvulnerable();
}

/* EndAbility 清理：被提前打断（受击 / IASA 让位）时无敌帧可能还没到期，手动摘掉 */
void UMy_AuraDodgeAbility::OnTimelineCleanup()
{
	RemoveInvulnerable();
}

/* 完美闪避：无敌帧 + 闪避中挡掉了一次伤害（My_ExeCalc_Damage 发来的事件）。
 * 一次闪避只播一次 —— 多段攻击 / 多颗投射物可能连续命中无敌帧。
 * 把起点 / 方向 / 距离塞进 Cue 参数：Cue 里把拖尾从起点铺到终点（起点 + 方向 * 距离） */
void UMy_AuraDodgeAbility::OnPerfectDodgeEvent(FGameplayEventData Payload)
{
	if (bPerfectDodgeTriggered) return;
	bPerfectDodgeTriggered = true;

	if (!PerfectDodgeCueTag.IsValid()) return;

	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	if (ASC == nullptr) return;

	FGameplayCueParameters CueParams;
	CueParams.Location = DodgeStartLocation;
	CueParams.Normal = DodgeDirection;
	CueParams.RawMagnitude = DodgeDistance;
	CueParams.Instigator = const_cast<AActor*>(Payload.Instigator.Get());

	// 本机操控（主机自己闪避，或客户端收到 RPC 重放事件后）：用本地起点本地播，不走多播
	if (GetActorInfo().IsLocallyControlled())
	{
		ASC->InvokeGameplayCueEvent(PerfectDodgeCueTag, EGameplayCueEvent::Executed, CueParams);
		return;
	}

	// 服务器上、操控者在客户端：只通知拥有者，让它用自己的起点播
	if (K2_HasAuthority())
	{
		if (UMy_AuraAbilitySystemComponent* MyASC = Cast<UMy_AuraAbilitySystemComponent>(ASC))
		{
			MyASC->Client_NotifyPerfectDodge();
		}
	}
}

void UMy_AuraDodgeAbility::OnMontageCompleted()
{
	FinishTimeline(false);
}

void UMy_AuraDodgeAbility::OnMontageInterrupted()
{
	FinishTimeline(true);
}

/* 有移动输入就按输入方向滚（平面化，别往地里/天上滚），没输入就朝角色正面滚。
 * 联机备注：服务器上客户端角色拿不到本地移动输入，会退回角色朝向；
 *          角色本来就 bOrientRotationToMovement 朝着移动方向，通常一致 */
FVector UMy_AuraDodgeAbility::GetDodgeDirection() const
{
	const ACharacter* Character = Cast<ACharacter>(GetAvatarActorFromActorInfo());
	if (Character == nullptr) return FVector::ForwardVector;

	FVector Direction = Character->GetLastMovementInputVector();
	Direction.Z = 0.f;
	if (!Direction.Normalize())
	{
		Direction = Character->GetActorForwardVector();
		Direction.Z = 0.f;
		Direction.Normalize();
	}
	return Direction;
}

void UMy_AuraDodgeAbility::ApplyDisplacement(const FVector& Direction)
{
	ACharacter* Character = Cast<ACharacter>(GetAvatarActorFromActorInfo());
	if (Character == nullptr) return;

	// 配了 Montage：位移交给 Root Motion，这里只把终点告诉 Motion Warping
	if (DodgeMontage != nullptr)
	{
		const FVector TargetLocation = Character->GetActorLocation() + Direction * DodgeDistance;
		ApplyMotionWarpTarget(TargetLocation, Direction.Rotation());
		return;
	}

	// 没配 Montage：占位位移，速度单独配（DodgeSpeed），跟 i-frame 时长（ActiveTime）解耦
	// 距离为 0 时（原地闪避 / 调判定用）不调 LaunchCharacter，免得白切一帧 MOVE_Falling
	if (DodgeDistance > 0.f)
	{
		const float Speed = DodgeSpeed > 0.f ? DodgeSpeed : DodgeDistance / ActiveTime;
		Character->LaunchCharacter(Direction * Speed, true, true);
	}
}

void UMy_AuraDodgeAbility::ApplyInvulnerable()
{
	if (InvulnerableEffectClass == nullptr) return;

	FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(InvulnerableEffectClass, GetAbilityLevel());
	if (!SpecHandle.IsValid() || !SpecHandle.Data.IsValid()) return;

	// 持续时间以 ActiveTime 为准，资产里的 Duration 只是兜底
	SpecHandle.Data->SetDuration(ActiveTime, true);

	InvulnerableHandle = ApplyGameplayEffectSpecToOwner(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, SpecHandle);
}

void UMy_AuraDodgeAbility::RemoveInvulnerable()
{
	if (!InvulnerableHandle.IsValid()) return;

	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo())
	{
		ASC->RemoveActiveGameplayEffect(InvulnerableHandle);
	}
	InvulnerableHandle.Invalidate();
}
