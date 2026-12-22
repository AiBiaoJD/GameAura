// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "My_AuraGameplayAbilityBase.generated.h"

/**
 *
 */
UCLASS()
class AURA_API UMy_AuraGameplayAbilityBase : public UGameplayAbility
{
	GENERATED_BODY()

public:

	//根据InputAction的Tag 和 StartUpInputTag 去激活能力
	UPROPERTY(EditAnywhere, Category = "My_Ability|Common|Input")
	FGameplayTag StartUpInputTag;

	/* 输入缓冲开关：打开后，按下瞬间即使放不出来（正在闪避 / 冷却中 / 被挡），
	 * ASC 也会记下这次输入，在窗口内每帧重试，能激活就补发一次。
	 * 只对"0.15s 内失败原因会消失"的情况有意义（正在忙 / 被挡），CD 中按的会自然过期 */
	UPROPERTY(EditDefaultsOnly, Category = "My_Ability|Common|Input")
	bool bEnableInputBuffer = false;

	/* 输入缓冲窗口覆盖（秒）：0 = 用 ASC 上的全局 InputBufferWindow（0.15）。
	 * 只在 bEnableInputBuffer = true 时有意义 —— 闪避 0.15 / 格挡 0.2 / 法术 0.1 可以分开配 */
	UPROPERTY(EditDefaultsOnly, Category = "My_Ability|Common|Input")
	float InputBufferWindowOverride = 0.f;

	virtual FString GetDescription(int32 Level);
	virtual FString GetNextLevelDescription(int32 Level);
	static FString GetLockDescription(int32 LevelRequirement);

protected:
	float GetManaCost(int32 InLevel = 1) const;
	float GetCooldown(int32 InLevel = 1) const;
};
