#pragma once
#include "GameplayEffect.h"
#include "GameplayEffectTypes.h"
#include "My_AuraAbilityTypes.generated.h"

// ★ ApplyGE 之前的「参数原料箱」
//   填：GA 侧从蓝图配好值（MakeDamageEffectParamsFromClassDefaults）
//   存：投射物的 UPROPERTY 成员，跨越飞行时间
//   用：命中时交给 ApplyDamageEffect 分流到【三个地方】——
//       ① 造 Spec 的原料：DamageGameplayEffectClass / AbilityLevel
//       ② 调用对象：      SourceASC（谁造）/ TargetASC（谁挨打）
//       ③ SetByCaller（float 数值，给 ExecCalc 读）：
//            BaseDamage / DamageType / DebuffChance/Damage/Duration/Frequency
//       ④ Context（非 float，给 ExecCalc / Post 读）：
//            DeathImpulse（死亡冲量，FVector 塞不进 SetByCaller）
USTRUCT(BlueprintType)
struct FMy_DamageEffectParams
{
	GENERATED_BODY()

	FMy_DamageEffectParams()
	{
	}

	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<UObject> WorldContextObject = nullptr;
	UPROPERTY(BlueprintReadWrite)
	TSubclassOf<UGameplayEffect> DamageGameplayEffectClass = nullptr;
	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<UAbilitySystemComponent> SourceASC;
	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<UAbilitySystemComponent> TargetASC;

	UPROPERTY(BlueprintReadWrite)
	float BaseDamage = 0.f;
	UPROPERTY(BlueprintReadWrite)
	float AbilityLevel = 1.f;
	UPROPERTY(BlueprintReadWrite)
	FGameplayTag DamageType = FGameplayTag();

	UPROPERTY(BlueprintReadWrite)
	float DebuffChance = 0.f;
	UPROPERTY(BlueprintReadWrite)
	float DebuffDamage = 0.f;
	UPROPERTY(BlueprintReadWrite)
	float DebuffFrequency = 0.f;
	UPROPERTY(BlueprintReadWrite)
	float DebuffDuration = 0.f;

	UPROPERTY(BlueprintReadWrite)
	float DeathImpulseMagnitude = 0.f;
	UPROPERTY(BlueprintReadWrite)
	FVector DeathImpulse = FVector(0.f, 0.f, 0.f);

	UPROPERTY(BlueprintReadWrite)
	float KnockbackChance = 0.f;
	UPROPERTY(BlueprintReadWrite)
	float KnockbackMagnitude = 0.f;
	UPROPERTY(BlueprintReadWrite)
	FVector Knockback = FVector(0.f, 0.f, 0.f);

	/** 削韧 / 冲击力（SetByCaller My_EffectData.Poise）：>= 目标阈值才触发 HitReact；0 = 任何伤害都硬直 */
	UPROPERTY(BlueprintReadWrite)
	float PoiseDamage = 0.f;

	/** 危招：不可格挡（挂 My_Attack.Unblockable 到 GE 的 DynamicAssetTags，ExecCalc 跳过格挡判定） */
	UPROPERTY(BlueprintReadWrite)
	bool bUnblockable = false;

	UPROPERTY(BlueprintReadWrite)
	bool bIsRadialDamage = false;
	UPROPERTY(BlueprintReadWrite)
	float RadialDamageInnerRadius = 0.f;
	UPROPERTY(BlueprintReadWrite)
	float RadialDamageOuterRadius = 0.f;
	UPROPERTY(BlueprintReadWrite)
	FVector RadialDamageOrigin = FVector::ZeroVector;
};

// ★ 和上面的 FMy_DamageEffectParams 别搞混（同一个文件，但活在不同阶段）：
//   FMy_DamageEffectParams       = 「进」：调用前的原料箱。GA/蓝图填好 → 传给 ApplyDamageEffect → 立刻拆进 GE Spec，之后不再跟着走
//   FMY_AuraGamePlayEffectContext = 「出」：GE 自带的 Context 子类，继承 FGameplayEffectContext。
//       ApplyDamageEffect 里写进去（SetIsBlockedHit / SetPoiseDamage / SetDeathImpulse ...）
//       → 跟着 GameplayEffectSpec 走过 ExecCalc，再到 PostGameplayEffectExecute / HandleIncomingDamage
//       → 给「算完伤害之后」的环节读：飘字、飙血、削韧判定（Poise）、死亡冲量、客户端显示；会 NetSerialize 复制
//   一句话：Params 是进去的参数（只活到 ApplyDamageEffect），Context 是出来的结果（ExecCalc → AttributeSet 一路带着）
USTRUCT(BlueprintType)
struct FMY_AuraGamePlayEffectContext : public FGameplayEffectContext
{
	GENERATED_BODY()

public:
	bool IsCriticalHit() const { return bIsCriticalHit; };
	bool IsBlockedHit() const { return bIsBlockedHit; };
	bool IsSuccessfulDebuff() const { return bIsSuccessfulDebuff; };
	float GetDebuffDamage() const { return DebuffDamage; };
	float GetDebuffFrequency() const { return DebuffFrequency; };
	float GetDebuffDuration() const { return DebuffDuration; };
	FGameplayTag GetDamageType() const { return DamageType; };
	FVector GetDeathImpulse() const { return DeathImpulse; };
	FVector GetKnockback() const { return Knockback; };
	bool IsRadialDamage() const { return bIsRadialDamage; };
	float GetPoiseDamage() const { return PoiseDamage; };
	float GetRadialDamageInnerRadius() const { return RadialDamageInnerRadius; };
	float GetRadialDamageOuterRadius() const { return RadialDamageOuterRadius; };
	FVector GetRadialDamageOrigin() const { return RadialDamageOrigin; };

	void SetIsCriticalHit(bool bInCriticalHit) { bIsCriticalHit = bInCriticalHit; }
	void SetIsBlockedHit(bool bInBlockedHit) { bIsBlockedHit = bInBlockedHit; }
	void SetIsSuccessfulDebuff(bool bInSuccessfulDebuff) { bIsSuccessfulDebuff = bInSuccessfulDebuff; }
	void SetDebuffDamage(float InDamage) { DebuffDamage = InDamage; };
	void SetDebuffFrequency(float InFrequency) { DebuffFrequency = InFrequency; };
	void SetDebuffDuration(float InDuration) { DebuffDuration = InDuration; };
	void SetDamageType(const FGameplayTag& InDamageType) { DamageType = InDamageType; };
	void SetDeathImpulse(FVector InDeathImpulse) { DeathImpulse = InDeathImpulse; };
	void SetKnockback(FVector InKnockback) { Knockback = InKnockback; };
	void SetIsRadialDamage(bool bInIsRadialDamage) { bIsRadialDamage = bInIsRadialDamage; };
	void SetPoiseDamage(float InPoiseDamage) { PoiseDamage = InPoiseDamage; };
	void SetRadialDamageInnerRadius(float InInnerRadius) { RadialDamageInnerRadius = InInnerRadius; };
	void SetRadialDamageOuterRadius(float InOuterRadius) { RadialDamageOuterRadius = InOuterRadius; };
	void SetRadialDamageOrigin(const FVector& InOrigin) { RadialDamageOrigin = InOrigin; };

	/** Returns the actual struct used for serialization, subclasses must override this! */
	virtual UScriptStruct* GetScriptStruct() const
	{
		return StaticStruct();
	}

	/** Custom serialization, subclasses must override this */
	virtual bool NetSerialize(FArchive& Ar, class UPackageMap* Map, bool& bOutSuccess);

	/** Creates a copy of this context, used to duplicate for later modifications */
	virtual FMY_AuraGamePlayEffectContext* Duplicate() const
	{
		FMY_AuraGamePlayEffectContext* NewContext = new FMY_AuraGamePlayEffectContext();
		*NewContext = *this;
		if (GetHitResult())
		{
			// Does a deep copy of the hit result
			NewContext->AddHitResult(*GetHitResult(), true);
		}
		return NewContext;
	}

protected:
	UPROPERTY()
	bool bIsBlockedHit = false;

	UPROPERTY()
	bool bIsCriticalHit = false;

	UPROPERTY()
	bool bIsSuccessfulDebuff = false;

	UPROPERTY()
	float DebuffDamage = 0.f;

	UPROPERTY()
	float DebuffFrequency = 0.f;

	UPROPERTY()
	float DebuffDuration = 0.f;

	UPROPERTY()
	FGameplayTag DamageType = FGameplayTag();

	UPROPERTY()
	FVector DeathImpulse = FVector(0.f, 0.f, 0.f);

	UPROPERTY()
	FVector Knockback = FVector(0.f, 0.f, 0.f);

	UPROPERTY()
	float PoiseDamage = 0.f;

	UPROPERTY()
	bool bIsRadialDamage = false;

	UPROPERTY()
	float RadialDamageInnerRadius = 0.f;

	UPROPERTY()
	float RadialDamageOuterRadius = 0.f;

	UPROPERTY()
	FVector RadialDamageOrigin = FVector(0.f, 0.f, 0.f);
};

template <>
struct TStructOpsTypeTraits<FMY_AuraGamePlayEffectContext> : public TStructOpsTypeTraitsBase2<FMY_AuraGamePlayEffectContext>
{
	enum
	{
		WithNetSerializer = true,
		WithCopy = true // Necessary so that TSharedPtr<FHitResult> Data is copied around
	};
};
