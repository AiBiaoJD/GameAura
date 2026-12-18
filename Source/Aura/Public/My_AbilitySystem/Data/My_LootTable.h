// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
/* TSubclassOf 比较 / 取类要完整类型，不能只前向声明 AEnemy_Characte */
#include "My_Character/Enemy_Characte.h"
#include "My_LootTable.generated.h"

class UTexture2D;
class UStaticMesh;

/*
 * 物品稀有度：决定颜色/品质（白绿蓝紫金），目前只用于展示，不参与数值计算
 */
UENUM(BlueprintType)
enum class EMy_ItemRarity : uint8
{
	Common,     // 白
	Uncommon,   // 绿
	Rare,       // 蓝
	Epic,       // 紫
	Legendary   // 金
};

/* 稀有度对应的显示颜色（白/绿/蓝/紫/金）：光柱、拾取列表、名字染色共用 */
inline FLinearColor GetItemRarityColor(EMy_ItemRarity Rarity)
{
	switch (Rarity)
	{
	/* 纯色：主通道拉满、其余通道压低；Additive 下强度别超过 1，否则会过曝发白 */
	case EMy_ItemRarity::Uncommon: return FLinearColor(0.05f, 0.85f, 0.15f);
	case EMy_ItemRarity::Rare: return FLinearColor(0.05f, 0.30f, 1.00f);
	case EMy_ItemRarity::Epic: return FLinearColor(0.55f, 0.10f, 1.00f);
	case EMy_ItemRarity::Legendary: return FLinearColor(1.00f, 0.55f, 0.05f);
	default: return FLinearColor(0.85f, 0.85f, 0.85f);
	}
}

/*
 * 物品表的一行（My_DT_Items）：描述「这个东西是什么」
 *
 * 行名（RowName）就是物品 ID，例如 HealthPotion / GoblinTooth。
 * 掉落表只引用物品 ID，不重复存名字/图标/拾取物类，改物品只改这一张表。
 */
USTRUCT(BlueprintType)	
struct FMy_ItemRow : public FTableRowBase
{
	GENERATED_BODY()

	/* 显示名：Toast、背包 UI 用 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Item")
	FText DisplayName;

	/* 稀有度：白/绿/蓝/紫/金 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Item")
	EMy_ItemRarity Rarity = EMy_ItemRarity::Common;

	/* 图标（背包/拾取 UI 用，可选） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Item")
	TSoftObjectPtr<UTexture2D> Icon;

	/* 掉在地上时生成的 Actor 类：药水选现有药水蓝图，材料选 My_BP_LootPickup（AMy_LootPickup 的子类） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Item")
	TSubclassOf<AActor> PickupClass;

	/* 掉在地上显示的静态网格（在表里选模型：加新物品只改这里，不用改蓝图） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Item")
	TSoftObjectPtr<UStaticMesh> WorldMesh;

	/* 地上模型的缩放（不同模型大小差异大时用，1 = 原始大小） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Item", meta = (ClampMin = "0.01"))
	float WorldScale = 1.f;

	/* 单格最大堆叠数（目前预留，背包 UI 做的时候用） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Item")
	int32 MaxStack = 99;
};

/*
 * 掉落条目：掉落池里的一项 —— 掉什么、掉几个、多大概率、几级起掉
 */
USTRUCT(BlueprintType)
struct FMy_LootEntry
{
	GENERATED_BODY()

	/* 指向物品表（My_DT_Items）的一行。
	 * 留空 = Empty 条目：被抽中时表示「这次什么都没掉」，用来配空手概率 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Entry")
	FDataTableRowHandle ItemRow;

	/* 掉落数量下限 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Entry", meta = (ClampMin = "1"))
	int32 MinCount = 1;

	/* 掉落数量上限（小于 MinCount 时按 MinCount 处理） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Entry", meta = (ClampMin = "1"))
	int32 MaxCount = 1;

	/* 权重：被抽中的概率 = 自己的 Weight / 池内所有有效条目 Weight 之和；0 = 不参与抽取 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Entry", meta = (ClampMin = "0.0"))
	float Weight = 1.f;

	/* 等级门槛：怪物等级 >= MinLevel 才参与抽取（低级怪只掉白，高级怪才掉紫就靠它） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Entry", meta = (ClampMin = "1"))
	int32 MinLevel = 1;

	/* 等级上限：0 = 不设上限；> 0 时怪物等级 <= MaxLevel 才参与抽取 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Entry", meta = (ClampMin = "0"))
	int32 MaxLevel = 0;
};

/*
 * 掉落池：一组候选条目 + 抽取次数。
 * 一只怪可以配多个池：例如「必掉池」（Rolls 1~1）+「稀有池」（Rolls 0~1，里面放 Empty 占权重）
 */
USTRUCT(BlueprintType)
struct FMy_LootPool
{
	GENERATED_BODY()

	/* 最少抽几次（0 = 这个池可能一次都不抽） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Pool", meta = (ClampMin = "0"))
	int32 MinRolls = 1;

	/* 最多抽几次（每抽一次，从 Entries 里按 Weight 选一个） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Pool", meta = (ClampMin = "0"))
	int32 MaxRolls = 1;

	/* 池内候选条目 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Pool")
	TArray<FMy_LootEntry> Entries;
};

/*
 * 掉落表的一行（My_DT_LootTable）= 一种怪物
 *
 * RowName 只当可读名字用（如 Goblin_Melee），真正决定「哪只怪用这一行」的是 EnemyClass：
 * 表里没配 EnemyClass 的敌人，死亡时查不到行 → 不掉落。
 * 这样加新敌人 / 改掉落只动这一张表，不用打开每个敌人蓝图。
 */
USTRUCT(BlueprintType)
struct FMy_LootTableRow : public FTableRowBase
{
	GENERATED_BODY()

	/* 哪只怪用这一行：编辑器下拉选敌人蓝图类（如 BP_Goblin） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Table")
	TSubclassOf<AEnemy_Characte> EnemyClass;

	/* 这只怪的掉落池列表，按顺序依次 roll */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Table")
	TArray<FMy_LootPool> Pools;

	/* 掉落物散布半径（厘米）：在尸体脚底周围 ±SpawnRadius 内随机生成 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Table", meta = (ClampMin = "0.0"))
	float SpawnRadius = 180.f;

	/* 掉落物生成高度（相对尸体脚底，厘米）：调大一点避免被尸体/地面挡住 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Table", meta = (ClampMin = "0.0"))
	float SpawnHeight = 100.f;

	/* 调试：生成掉落物时画一个黄色球标出生成点（调位置用，平时关掉） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Table")
	bool bDebugDrawSpawn = false;
};

/*
 * 一次 roll 的最终结果：哪件物品 + 一共掉几个（同一物品多次抽中会合并成一条）
 */
USTRUCT(BlueprintType)
struct FMy_LootDrop
{
	GENERATED_BODY()

	/* 物品表里的那一行（RowName 是物品 ID，DataTable 指向 My_DT_Items） */
	UPROPERTY(BlueprintReadOnly, Category = "My_Loot Drop")
	FDataTableRowHandle ItemRow;

	/* 合并后的总数量 */
	UPROPERTY(BlueprintReadOnly, Category = "My_Loot Drop")
	int32 Count = 0;
};
