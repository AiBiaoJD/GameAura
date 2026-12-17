// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "My_GameState.generated.h"

class UDataTable;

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
};
