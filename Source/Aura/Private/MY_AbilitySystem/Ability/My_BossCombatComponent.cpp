// Copyright ABiao

#include "My_AbilitySystem/Ability/My_BossCombatComponent.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "My_AuraGamePlayTags_Singleton.h"

/* 构造：打开 Tick。Tick 本身只在 bShowDebug 打开时打印调试信息，平时空转 */
UMy_BossCombatComponent::UMy_BossCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
}

/* 世界时间（秒）：MinAttackInterval 和 LastMoveTime 都用它算，World 为空时返回 0 */
float UMy_BossCombatComponent::GetNow() const
{
	const UWorld* World = GetWorld();
	return World ? World->GetTimeSeconds() : 0.f;
}

/* 拿 Owner（Boss）的 ASC：先按 IAbilitySystemInterface 接口取，取不到再 FindComponentByClass 兜底 */
UAbilitySystemComponent* UMy_BossCombatComponent::GetOwnerASC() const
{
	AActor* Owner = GetOwner();
	if (Owner == nullptr)
	{
		return nullptr;
	}
	if (IAbilitySystemInterface* ASI = Cast<IAbilitySystemInterface>(Owner))
	{
		return Cast<UAbilitySystemComponent>(ASI->GetAbilitySystemComponent());
	}
	return Owner->FindComponentByClass<UAbilitySystemComponent>();
}

/* Boss 是否已发怒：看 ASC 上有没有 My_State.Enraged（发怒 GA 挂的），阶段过滤用 */
bool UMy_BossCombatComponent::IsEnraged() const
{
	const UAbilitySystemComponent* ASC = GetOwnerASC();
	return ASC != nullptr && ASC->HasMatchingGameplayTag(FMy_AuraGameplayTags::GetInstance().My_State_Enraged);
}

/* 当前生效的出招间隔：发怒后（Phase 2）用更短的 EnragedMinAttackInterval，出招更密 */
float UMy_BossCombatComponent::GetCurrentMinAttackInterval() const
{
	return IsEnraged() ? EnragedMinAttackInterval : MinAttackInterval;
}

/* 是否正在出招：① 刚出招不到当前出招间隔（发怒后更短）；② 角色当前正播着蒙太奇（这招还没打完） */
bool UMy_BossCombatComponent::IsBusy() const
{
	if (GetNow() - LastMoveTime < GetCurrentMinAttackInterval())
	{
		return true;
	}
	const ACharacter* OwnerChar = Cast<ACharacter>(GetOwner());
	return OwnerChar != nullptr && OwnerChar->GetCurrentMontage() != nullptr;
}

/* 这招是否在冷却：
 * 冷却不存本组件，直接读 GA 自己的 Cooldown GameplayEffect（单一真相源）：
 *   1. 在 ASC 的已授予技能里找 AbilityTags 含 AbilityTag 的那个 spec；
 *   2. 用 GetCooldownTags() 拿这个 GA 冷却 GE 的 Tag（CooldownGameplayEffectClass 的 GrantedTags）；
 *   3. 这些 Tag 只要有一个挂在 ASC 上 = 正在冷却（和引擎 CheckCooldown 的判定一样）。
 * 注意：GA 的 AbilityTags 没填对 / 没配 Cooldown GE → 这里会当成「永远不在冷却」 */
bool UMy_BossCombatComponent::IsMoveOnCooldown(const FGameplayTag& AbilityTag) const
{
	const UAbilitySystemComponent* ASC = GetOwnerASC();
	if (ASC == nullptr || !AbilityTag.IsValid())
	{
		return false;
	}
	for (const FGameplayAbilitySpec& Spec : ASC->GetActivatableAbilities())
	{
		if (Spec.Ability == nullptr || !Spec.Ability->AbilityTags.HasTag(AbilityTag))
		{
			continue;
		}
		const FGameplayTagContainer* CooldownTags = Spec.Ability->GetCooldownTags();
		if (CooldownTags != nullptr && CooldownTags->Num() > 0 && ASC->HasAnyMatchingGameplayTags(*CooldownTags))
		{
			return true;
		}
	}
	return false;
}

/* 这一条招式现在能不能用：
 *   Tag 有效、权重 > 0 → 不在冷却 → 阶段过滤（发怒前/后）→ 距离在 [MinRange, MaxRange] 内。
 *  距离用 3D FVector::Dist（Boss 和玩家 Z 差大时要注意，MaxRange 会被压缩） */
bool UMy_BossCombatComponent::IsMoveAvailable(int32 Index, AActor* Target) const
{
	if (!Moves.IsValidIndex(Index))
	{
		return false;
	}
	const FMy_BossMove& Move = Moves[Index];
	if (!Move.AbilityTag.IsValid() || Move.Weight <= 0.f)
	{
		return false;
	}
	if (IsMoveOnCooldown(Move.AbilityTag))
	{
		return false;
	}
	const bool bEnraged = IsEnraged();
	if (Move.bOnlyWhenEnraged && !bEnraged)
	{
		return false;
	}
	if (Move.bOnlyBeforeEnraged && bEnraged)
	{
		return false;
	}
	if (Target != nullptr && GetOwner() != nullptr)
	{
		const float Dist = FVector::Dist(GetOwner()->GetActorLocation(), Target->GetActorLocation());
		if (Dist < Move.MinRange || Dist > Move.MaxRange)
		{
			return false;
		}
	}
	return true;
}

/* BT Service 用：不激活技能，只回答「现在有没有一招能用」。
 * 目标为空或正在出招 → false；否则任意一条 IsMoveAvailable 就 true（给黑板 bCanAttack） */
bool UMy_BossCombatComponent::CanStartMove(AActor* Target) const
{
	if (Target == nullptr || IsBusy())
	{
		return false;
	}
	for (int32 i = 0; i < Moves.Num(); ++i)
	{
		if (IsMoveAvailable(i, Target))
		{
			return true;
		}
	}
	return false;
}

/* 选招：把所有「可用」的招式收进候选（同时排除上一招），按 Weight 加权随机抽一个。
 * 兜底：候选为空（只剩上一招能用）→ 允许重复上一招；连上一招也不可用 → INDEX_NONE */
int32 UMy_BossCombatComponent::PickMoveIndex(AActor* Target) const
{
	TArray<int32> Candidates;
	float TotalWeight = 0.f;
	for (int32 i = 0; i < Moves.Num(); ++i)
	{
		if (!IsMoveAvailable(i, Target))
		{
			continue;
		}
		// 不重复上一招
		if (i == LastMoveIndex && Moves.Num() > 1)
		{
			continue;
		}
		Candidates.Add(i);
		TotalWeight += Moves[i].Weight;
	}
	// 只剩上一招能用（其他都在冷却 / 不满足距离）→ 允许重复
	if (Candidates.Num() == 0)
	{
		if (Moves.IsValidIndex(LastMoveIndex) && IsMoveAvailable(LastMoveIndex, Target))
		{
			return LastMoveIndex;
		}
		return INDEX_NONE;
	}
	if (TotalWeight <= 0.f)
	{
		return INDEX_NONE;
	}
	float Roll = FMath::FRandRange(0.f, TotalWeight);
	for (int32 Index : Candidates)
	{
		Roll -= Moves[Index].Weight;
		if (Roll <= 0.f)
		{
			return Index;
		}
	}
	return Candidates.Last();
}

/* BT Task 用：选一招 → TryActivateAbilitiesByTag 激活。
 * 只有激活成功才更新 LastMoveIndex / LastMoveTime（失败不占冷却、不占出招间隔）；
 * 真正的冷却由 GA 的 Cooldown GE 在 CommitAbility 时挂上 */
bool UMy_BossCombatComponent::TryActivateMove(AActor* Target)
{
	if (Target == nullptr || IsBusy())
	{
		return false;
	}
	UAbilitySystemComponent* ASC = GetOwnerASC();
	if (ASC == nullptr)
	{
		return false;
	}
	const int32 Index = PickMoveIndex(Target);
	if (Index == INDEX_NONE)
	{
		return false;
	}
	FGameplayTagContainer Tags;
	Tags.AddTag(Moves[Index].AbilityTag);
	const bool bActivated = ASC->TryActivateAbilitiesByTag(Tags);
	if (bActivated)
	{
		// 只有真的激活成功才算「出过招」；失败（缺资源/被别的 GA 挡）不占冷却、不占出招间隔
		LastMoveIndex = Index;
		LastMoveTime = GetNow();
	}
	return bActivated;
}

/* ResetBoss 时调：只清「上一招 / 出招间隔」记录。
 * GA 的冷却 GE 不在这里清（玩家重生 3s 冷却早过了；要立刻清零可在 ResetBoss 里 RemoveActiveGameplayEffect） */
void UMy_BossCombatComponent::ResetMoves()
{
	LastMoveIndex = INDEX_NONE;
	LastMoveTime = -1000.f;
}

/* 调试打印（bShowDebug 勾上才跑）：
 * 第 1 行：Boss 名 | 上一招 Tag | Busy Y/N；下面每行：每招的 CD（冷却中）/ OK（可用） */
void UMy_BossCombatComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!bShowDebug || GEngine == nullptr || GetOwner() == nullptr)
	{
		return;
	}
	FString Text = FString::Printf(TEXT("[Boss] %s | Last:%s | Busy:%s\n"), *GetOwner()->GetName(),
		Moves.IsValidIndex(LastMoveIndex) ? *Moves[LastMoveIndex].AbilityTag.GetTagName().ToString() : TEXT("-"),
		IsBusy() ? TEXT("Y") : TEXT("N"));
	for (const FMy_BossMove& Move : Moves)
	{
		Text += FString::Printf(TEXT("  %s : %s\n"), *Move.AbilityTag.GetTagName().ToString(),
			IsMoveOnCooldown(Move.AbilityTag) ? TEXT("CD") : TEXT("OK"));
	}
	GEngine->AddOnScreenDebugMessage(0x0B055, 0.f, FColor::Orange, Text);
}
