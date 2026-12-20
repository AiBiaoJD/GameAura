// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "My_GameState.generated.h"

class UDataTable;
class UStaticMesh;
class UMy_LootBeamStyle;
class UMy_LootAnimStyle;
class UMy_LootSoundStyle;

/*
 * 游戏状态（每张图一个，服务器和所有客户端都有）
 *
 * 物品表放这里：客户端没有 GameMode，但 GameState 两端都有；
 * 在蓝图子类 BP_MyGameState 的类默认值里配好 ItemTable，两端加载出来就是同一份，不用复制。
 */
UCLASS()
class AURA_API AMy_GameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	/* 物品表（My_DT_Items）：在 BP_MyGameState 的类默认值里选 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "My_Loot")
	TObjectPtr<UDataTable> ItemTable;

	UFUNCTION(BlueprintPure, Category = "My_Loot")
	UDataTable* GetItemTable() const { return ItemTable; }

	/* ==================== 材料类掉落物统一表现（BP_MyGameState 类默认值里配一次，所有材料共用） ==================== */

	/* 开关：关掉就改回读物品表每行的 WorldMesh / WorldScale（以后武器等特殊掉落用） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "My_Loot")
	bool bUseDefaultLootVisual = true;

	/* 统一地上模型（比如 SM_LootBag）：为空则回退到物品表每行的 WorldMesh */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "My_Loot")
	TObjectPtr<UStaticMesh> DefaultLootMesh;

	/* 统一缩放：改这一个数，所有材料掉落物一起变（表里的 WorldScale 在开关打开时会被忽略） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "My_Loot", meta = (ClampMin = "0.01"))
	float DefaultLootScale = 0.3f;

	/* 统一掉落高度（离地 cm）：掉落物在这个高度生成，然后自然落到地面；改一次所有材料生效 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "My_Loot", meta = (ClampMin = "0.0"))
	float LootDropHeight = 60.f;

	/* 统一水平散布半径（cm）：掉落物围绕怪物脚底随机散开；改一次所有材料生效 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "My_Loot", meta = (ClampMin = "0.0"))
	float LootSpawnRadius = 180.f;

	/* 掉落光柱全局样式（DA_LootBeamStyle）：五档稀有度的颜色/高度/粗细 + 地面光晕；为空时用 C++ 默认值 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "My_Loot")
	TObjectPtr<UMy_LootBeamStyle> LootBeamStyle;

	/* 掉落物弹跳/待机动画全局样式（DA_LootAnimStyle）：总开关 + 高度/缩放/自转曲线 + 待机浮动；为空走 C++ 默认公式 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "My_Loot")
	TObjectPtr<UMy_LootAnimStyle> LootAnimStyle;

	/* 拾取音效全局样式（DA_LootSoundStyle）：捡起时客户端播 2D 音效；为空不播 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "My_Loot")
	TObjectPtr<UMy_LootSoundStyle> LootSoundStyle;
};
