// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "My_BossCombatComponent.generated.h"

class UAbilitySystemComponent;

/** Boss 招式表的一条 */
USTRUCT(BlueprintType)
struct FMy_BossMove
{
	GENERATED_BODY()

	/** 激活哪个 GA：ASC->TryActivateAbilitiesByTag(AbilityTag)，GA 的 AbilityTags 里要有这个 Tag */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss|Move")
	FGameplayTag AbilityTag;

	/** 权重：可用（不在冷却、距离够）的招式里按权重随机。
	 *  冷却不在这里配：直接看 GA 自己的 Cooldown GameplayEffect（单一真相源，避免两处冷却对不上） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss|Move")
	float Weight = 1.f;

	/** 触发距离下限（cm） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss|Move")
	float MinRange = 0.f;

	/** 触发距离上限（cm） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss|Move")
	float MaxRange = 600.f;

	/** 只在发怒后（Phase 2）可用 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss|Move")
	bool bOnlyWhenEnraged = false;

	/** 只在发怒前（Phase 1）可用 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss|Move")
	bool bOnlyBeforeEnraged = false;
};

/**
 * Boss 专用招式调度器（挂在 Boss 蓝图）
 * 选招规则：阶段过滤 + 冷却 + 距离 + 权重随机 + 不重复上一招（只剩它可用时允许重复）
 * BT 只负责感知 / 追击 / 走位：BT Service 调 CanStartMove 写黑板 bCanAttack，BT Task 调 TryActivateMove 出招
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AURA_API UMy_BossCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	/** 构造：打开 Tick（目前只给 bShowDebug 的屏幕调试打印用） */
	UMy_BossCombatComponent();

	/** 招式表：每一条 = 一个招式（AbilityTag + 权重 + 距离段 + 阶段限制），按顺序随机 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss|Moves")
	TArray<FMy_BossMove> Moves;

	/** 两次出招之间的最小间隔（秒），Phase 1 用（没发怒时） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss|Moves")
	float MinAttackInterval = 0.6f;

	/** 发怒后（My_State.Enraged，Phase 2）的出招最小间隔（秒）：比 MinAttackInterval 小 = 出招更密 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss|Moves")
	float EnragedMinAttackInterval = 0.35f;

	/** 调试：屏幕左上角打印各招冷却 / 上一招 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss|Debug")
	bool bShowDebug = false;

	/** 现在能不能出招：不激活任何技能，只回答「有没有一招能用」。
	 *  BT Service 每 0.15~0.2s 调一次 → 写黑板 bCanAttack，Decorator 读它决定能不能进攻击分支 */
	UFUNCTION(BlueprintCallable, Category = "Boss|Moves")
	bool CanStartMove(AActor* Target) const;

	/** 选一招并激活：PickMoveIndex 按权重随机挑 → ASC->TryActivateAbilitiesByTag。
	 *  只有激活成功才记「上一招 / 出招时间」；返回是否激活成功（BT Task 调它） */
	UFUNCTION(BlueprintCallable, Category = "Boss|Moves")
	bool TryActivateMove(AActor* Target);

	/** 是否正在出招：播着蒙太奇（GetCurrentMontage != null），或刚出招不到 MinAttackInterval */
	UFUNCTION(BlueprintCallable, Category = "Boss|Moves")
	bool IsBusy() const;

	/** 清「上一招 / 出招间隔」记录（ResetBoss 时调；GA 冷却由各自的 Cooldown GE 管，不在这里清） */
	UFUNCTION(BlueprintCallable, Category = "Boss|Moves")
	void ResetMoves();

protected:
	/** Tick：仅在 bShowDebug 打开时在屏幕左上角打印「上一招 / 是否忙 / 每招 CD 或 OK」（调参用，录视频前关掉） */
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	/** 按权重随机挑一招：跳过不可用的、跳过上一招；只剩上一招可用时允许重复；没招可用返回 INDEX_NONE */
	int32 PickMoveIndex(AActor* Target) const;

	/** 这一条现在能不能用：Tag 有效 + 权重 > 0 + 不在冷却 + 阶段对 + 距离在 [MinRange, MaxRange] 内 */
	bool IsMoveAvailable(int32 Index, AActor* Target) const;

	/** 这招是否在冷却：查 ASC 上有没有挂该 GA 的冷却 Tag（和引擎 CheckCooldown 同一套判定） */
	bool IsMoveOnCooldown(const FGameplayTag& AbilityTag) const;

	/** 拿 Owner（Boss）的 ASC：优先 IAbilitySystemInterface，其次 FindComponentByClass */
	UAbilitySystemComponent* GetOwnerASC() const;

	/** Boss 是否已发怒（ASC 上挂着 My_State.Enraged） */
	bool IsEnraged() const;

	/** 当前生效的出招最小间隔：发怒用 EnragedMinAttackInterval，否则用 MinAttackInterval */
	float GetCurrentMinAttackInterval() const;

	/** 世界时间（秒）；World 为空时返回 0 */
	float GetNow() const;

	/** 上一招在 Moves 里的下标（INDEX_NONE = 还没出过招），用于「不重复上一招」和调试打印 */
	int32 LastMoveIndex = INDEX_NONE;

	/** 上一次成功出招的世界时间（秒），用来算 MinAttackInterval */
	float LastMoveTime = -1000.f;
};
