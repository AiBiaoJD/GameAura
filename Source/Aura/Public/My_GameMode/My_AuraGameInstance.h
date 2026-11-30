// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "My_AuraGameInstance.generated.h"

/**
 * 跨关卡存活的会话状态
 * 切关卡时 GameMode / HUD / Widget / ViewModel 全部销毁重建，只有它原地不动
 * 所以「我现在操作哪个存档」只能放这里；游戏数据本身一律在 SaveGame 里
 */
UCLASS()
class AURA_API UMy_AuraGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:

	/* 当前存档的文件名，读写存档时作为 SaveGameToSlot / LoadGameFromSlot 的第一个参数 */
	UPROPERTY()
	FString LoadSlotName = FString();

	/* 当前存档的索引，上面两个函数的第二个参数 */
	UPROPERTY()
	int32 LoadSlotIndex = 0;

	/* 上次停留的出生点标记，ChoosePlayerStart 按它在关卡里挑 PlayerStart */
	UPROPERTY()
	FName PlayerStartTag = FName();
};
