// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "My_LootAnimStyle.generated.h"

class UCurveFloat;

/*
 * 掉落物弹跳/待机动画的全局样式（一个 DataAsset 管所有掉落物）
 *
 * 用法：
 *   1. 内容浏览器右键 → Miscellaneous → Data Asset → 选 My_LootAnimStyle → 命名 DA_LootAnimStyle；
 *   2. 曲线资产：右键 → Miscellaneous → Curve → CurveFloat（横轴 = 秒，0 ~ DropDuration）；
 *   3. 打开 BP_MyGameState → 类默认值 → My_Loot → Loot Anim Style 选这个资产；
 *   4. 曲线留空时 C++ 有默认公式兜底（抛物线弹起 + Tanh 缩放缓动 + 匀速自转）。
 */
UCLASS(BlueprintType)
class AURA_API UMy_LootAnimStyle : public UDataAsset
{
	GENERATED_BODY()

public:
	/* 总开关：关掉就退回原来的简单自由落体 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Anim")
	bool bEnableDropAnim = true;

	/* 飞行段时长（秒）：曲线横轴 0 ~ 这个值 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Anim", meta = (ClampMin = "0.05"))
	float DropDuration = 0.85f;

	/* 相对高度曲线（横轴秒，纵轴 0~1 倍率）：输出 × LootDropHeight（GameState）= 整体离地高度 cm
	 * 没配就默认双段弹跳（主弹跳 0→1→0 + 小回弹 0→0.28→0）；Duration 到点强制落地 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Anim")
	TObjectPtr<UCurveFloat> DropHeightCurve;

	/* 整体缩放曲线（横轴秒，纵轴倍率）：乘 WorldScale；没配就默认 0.6 → 1.0 → 1.12 → 1.0 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Anim")
	TObjectPtr<UCurveFloat> DropScaleCurve;

	/* 自转曲线（横轴秒，纵轴 Yaw 角度）：没配就默认 0 → 360 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Anim")
	TObjectPtr<UCurveFloat> DropSpinCurve;

	/* 落地后上下浮动幅度（cm） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Anim", meta = (ClampMin = "0.0"))
	float IdleBobAmplitude = 2.5f;

	/* 落地后上下浮动周期（秒） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Anim", meta = (ClampMin = "0.1"))
	float IdleBobPeriod = 2.4f;

	/* 落地后慢速自转速度（度/秒） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Anim")
	float IdleSpinSpeed = 25.f;
};
