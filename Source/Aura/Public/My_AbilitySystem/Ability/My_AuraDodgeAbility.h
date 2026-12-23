// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "Aura/Public/My_AbilitySystem/Ability/My_AuraTimelineAbility.h"
#include "My_AuraDodgeAbility.generated.h"

class UAnimMontage;
class UGameplayEffect;

/*
 * 闪避（Evasion Ability）
 *
 * 时间轴 / IASA 由 UMy_AuraTimelineAbility 管，这里只写闪避自己的东西：
 *
 *   激活     ：CommitAbility（冷却 My_CoolDown.Dodge 0.8s）→ Cue → 位移 → StartTimeline
 *   位移     ：配了 DodgeMontage 走 Root Motion（终点由 Motion Warping 对齐，蓝图事件 ApplyMotionWarpTarget）；
 *              没配 Montage 用 LaunchCharacter 占位
 *   i-frame  ：OnActiveBegin（Startup 结束）挂 GE（Duration = ActiveTime，Granted Tag = My_State.Invulnerable），
 *              伤害结算入口 My_ExeCalc_Damage 见到这个 Tag 直接 return
 *   完美闪避 ：无敌帧挡掉伤害时 My_ExeCalc_Damage 发 My_Event.PerfectDodge → OnPerfectDodgeEvent 播 PerfectDodgeCueTag
 *              （Cue 参数带起点 / 方向 / 距离，Cue 里把蓝色拖尾从起点铺到终点）
 *   取消关系 ：激活瞬间取消攻击类技能（CancelAbilitiesWithTag），CancelWindowTime 之前也挡住它们；
 *              到点由基类放开（IASA），之后有别的技能激活闪避立刻让位结束
 *   收尾     ：OnTimelineCleanup 摘无敌帧（被提前打断时 GE 可能还没到期）
 *   联机     ：LocalPredicted + InstancedPerActor
 */
UCLASS()
class AURA_API UMy_AuraDodgeAbility : public UMy_AuraTimelineAbility
{
	GENERATED_BODY()

public:
	UMy_AuraDodgeAbility();

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	/* ---- 时间轴钩子 ---- */

	/** Startup 结束 → 进入 Active：开无敌帧 */
	virtual void OnActiveBegin() override;

	/** EndAbility 清理：摘无敌帧 */
	virtual void OnTimelineCleanup() override;

	UFUNCTION()
	void OnMontageCompleted();

	UFUNCTION()
	void OnMontageInterrupted();

	/* ---- 位移 ---- */

	/** 闪避距离（cm）：给 Motion Warping 算终点用；占位位移按 距离 / ActiveTime 换算速度 */
	UPROPERTY(EditDefaultsOnly, Category = "My_Ability|Dodge|Move")
	float DodgeDistance = 300.f;

	/** 占位位移速度（cm/s）：跟 DodgeDistance 分开配 —— 速度决定"冲出去"的手感，
	 *  i-frame 窗口由 ActiveTime 决定，两者不要绑死。0 = 退回 DodgeDistance / ActiveTime */
	UPROPERTY(EditDefaultsOnly, Category = "My_Ability|Dodge|Move")
	float DodgeSpeed = 1600.f;

	/** 闪避蒙太奇：时长 = Startup + Active + Recovery，带 Root Motion + Motion Warping Notify State。
	 *  留空则退回 LaunchCharacter 占位位移 */
	UPROPERTY(EditDefaultsOnly, Category = "My_Ability|Dodge|Move")
	TObjectPtr<UAnimMontage> DodgeMontage;

	/* ---- i-frame ---- */

	/** 无敌帧 GE：Granted Tag 配 My_State.Invulnerable，Duration 由代码按 ActiveTime 覆盖 */
	UPROPERTY(EditDefaultsOnly, Category = "My_Ability|Dodge|Invulnerable")
	TSubclassOf<UGameplayEffect> InvulnerableEffectClass;

	/* ---- 表现 ---- */

	/** 闪避 Cue：Tag 留空就不触发；激活那一刻调一次 */
	UPROPERTY(EditDefaultsOnly, Category = "My_Ability|Dodge|Cue")
	FGameplayTag DodgeCueTag;

	/** 完美闪避 Cue：无敌帧挡掉一次伤害时触发（普通闪避不触发）；留空不触发。
	 *  Cue 参数：Location = 闪避起点，Normal = 闪避方向，RawMagnitude = 闪避距离
	 *  （终点 = Location + Normal * RawMagnitude），Cue 里据此把拖尾从起点铺到终点 */
	UPROPERTY(EditDefaultsOnly, Category = "My_Ability|Dodge|Cue")
	FGameplayTag PerfectDodgeCueTag;

	/** 完美闪避事件（伤害结算在无敌帧早退时发来的 My_Event.PerfectDodge） */
	UFUNCTION()
	void OnPerfectDodgeEvent(FGameplayEventData Payload);

	/** 这次往哪滚：有移动输入按输入方向（平面化），没输入朝角色正面 */
	FVector GetDodgeDirection() const;

	void ApplyDisplacement(const FVector& Direction);

	/** 【蓝图实现】把闪避终点写给 Motion Warping。
	 *  蓝图里接：Get MotionWarpingComponent → AddOrUpdateWarpTargetFromLocationAndRotation(
	 *               Warp Target Name = 蒙太奇里 Notify State 用的名字（默认 Dodge）,
	 *               TargetLocation, TargetRotation)
	 *  C++ 不直接引 MotionWarping 模块（Aura.Build.cs 里没有这个依赖），所以这一步放蓝图 */
	UFUNCTION(BlueprintImplementableEvent, Category = "My_Ability|Dodge")
	void ApplyMotionWarpTarget(const FVector& TargetLocation, const FRotator& TargetRotation);

	void ApplyInvulnerable();
	void RemoveInvulnerable();

private:
	FActiveGameplayEffectHandle InvulnerableHandle;

	/* 完美闪避特效要从起点画到终点，所以激活时把起点 / 方向记下来 */
	FVector DodgeStartLocation = FVector::ZeroVector;
	FVector DodgeDirection = FVector::ForwardVector;
	bool bPerfectDodgeTriggered = false;
};
