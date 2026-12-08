// Copyright ABiao


#include "My_GameMode/My_LoadScreenSaveGame.h"

FMy_SavedMap UMy_LoadScreenSaveGame::GetSavedMapWithMapName(const FString& InMapName) const
{
	for (const FMy_SavedMap& Map : SavedMaps)
	{
		if (Map.MapAssetName == InMapName) return Map;
	}

	/* 没存过这个关卡：返回空结构，调用方当「什么都没变」处理 */
	return FMy_SavedMap();
}

bool UMy_LoadScreenSaveGame::HasMap(const FString& InMapName) const
{
	for (const FMy_SavedMap& Map : SavedMaps)
	{
		if (Map.MapAssetName == InMapName) return true;
	}
	return false;
}
