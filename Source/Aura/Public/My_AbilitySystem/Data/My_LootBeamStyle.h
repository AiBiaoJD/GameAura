// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "My_AbilitySystem/Data/My_LootTable.h"
#include "My_LootBeamStyle.generated.h"

/*
 * 单档稀有度的光柱样式
 */
USTRUCT(BlueprintType)
struct FMy_LootBeamRarityStyle
{
	GENERATED_BODY()

	/* 光柱 / 地面光晕共用的颜色 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Style")
	FLinearColor Color = FLinearColor::White;

	/* 光柱高度（圆锥缩放 Z，1.0 = 100cm） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Style", meta = (ClampMin = "0.1"))
	float BeamHeight = 0.9f;

	/* 光柱底面半径（圆锥缩放 XY，0.14 = 底面半径 7cm） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Style", meta = (ClampMin = "0.01"))
	float BeamRadius = 0.14f;
};

/*
 * 掉落光柱的全局样式面板（一个 DataAsset 管五档稀有度）
 *
 * 用法：
 *   1. 内容浏览器右键 → Miscellaneous → Data Asset → 选 My_LootBeamStyle → 命名 DA_LootBeamStyle；
 *   2. 打开 BP_MyGameState → 类默认值 → My_Loot → Loot Beam Style 选这个资产；
 *   3. 之后调光柱高度/粗细/颜色/地面光晕，只改 DA_LootBeamStyle 一个资产，所有掉落物一起变。
 * 不配这个资产时，C++ 里有一套默认值兜底。
 */
UCLASS(BlueprintType)
class AURA_API UMy_LootBeamStyle : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Beam")
	FMy_LootBeamRarityStyle Common;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Beam")
	FMy_LootBeamRarityStyle Uncommon;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Beam")
	FMy_LootBeamRarityStyle Rare;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Beam")
	FMy_LootBeamRarityStyle Epic;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Beam")
	FMy_LootBeamRarityStyle Legendary;

	/* 地面光晕（PointLight）强度 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Beam")
	float GlowIntensity = 350.f;

	/* 地面光晕（PointLight）照亮半径（cm） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Beam")
	float GlowRadius = 260.f;

	UFUNCTION(BlueprintPure, Category = "My_Loot Beam")
	const FMy_LootBeamRarityStyle& GetStyle(EMy_ItemRarity Rarity) const
	{
		switch (Rarity)
		{
		case EMy_ItemRarity::Uncommon: return Uncommon;
		case EMy_ItemRarity::Rare: return Rare;
		case EMy_ItemRarity::Epic: return Epic;
		case EMy_ItemRarity::Legendary: return Legendary;
		default: return Common;
		}
	}
};
