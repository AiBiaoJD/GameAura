// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "My_SaveGameTypes.generated.h"

/* 一个被存档的关卡 Actor
 * 只存三样：怎么认出它、它在哪、它自己那些标了 SaveGame 的变量 */
USTRUCT()
struct FMy_SavedActor
{
	GENERATED_BODY()

	/* 关卡里摆好的 Actor 名字，读档时按它配对
	 * 运行时 Spawn 的名字带随机后缀（BP_Enemy_C_1 / _2），下次进关卡对不上，那类 Actor 存不了 */
	UPROPERTY()
	FName ActorName = FName();

	/* 位置。ShouldLoadTransform 返回 false 的 Actor 会跳过恢复，位置交给它自己的逻辑 */
	UPROPERTY()
	FTransform Transform = FTransform();

	/* Actor 上标了 SaveGame 的 UPROPERTY 序列化出来的二进制
	 * 没标的字段读回来还是默认值，而且不报错、不警告 —— 最容易白查半天的地方 */
	UPROPERTY()
	TArray<uint8> Bytes;
};

/* TArray::Find 要用，按名字认 */
inline bool operator==(const FMy_SavedActor& Left, const FMy_SavedActor& Right)
{
	return Left.ActorName == Right.ActorName;
}

/* 一张关卡的存档记录
 * 换关卡是换 World，旧 World 整个销毁、Actor 全部重建，所以每个关卡各存一条，靠 MapAssetName 区分 */
USTRUCT()
struct FMy_SavedMap
{
	GENERATED_BODY()

	/* 这条记录属于哪张关卡。存的是【资产名】，即 .umap 的文件名，如 "AuraVillage"
	 * 写入：SaveWorldState 用 World->GetMapName() 去掉 StreamingLevelsPrefix 后的值
	 * 查询：HasMap / GetSavedMapWithMapName 拿它当 key
	 * 注意：不是显示名。传 "Aura Village" 进来会查不到，返回空结构 */
	UPROPERTY()
	FString MapAssetName = FString();

	UPROPERTY()
	TArray<FMy_SavedActor> SavedActors;
};
