// Copyright ABiao


#include "My_GameMode/MyGameModeBase.h"

#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"
#include "My_GameMode/My_AuraGameInstance.h"
#include "My_GameMode/My_LoadScreenSaveGame.h"
#include "My_UI/ViewModel/My_MVVM_LoadSlot.h"

void AMyGameModeBase::SaveSlotData(UMy_MVVM_LoadSlot* LoadSlot)
{
	if (!IsValid(LoadSlot) || LoadSlot->SlotName.IsEmpty()) return;

	USaveGame* SaveGameObject = UGameplayStatics::CreateSaveGameObject(LoadScreenSaveGameClass);
	UMy_LoadScreenSaveGame* LoadScreenSaveGame = Cast<UMy_LoadScreenSaveGame>(SaveGameObject);
	if (!LoadScreenSaveGame) return;

	LoadScreenSaveGame->SlotName = LoadSlot->SlotName;
	LoadScreenSaveGame->SlotIndex = LoadSlot->SlotIndex;
	LoadScreenSaveGame->PlayerName = LoadSlot->GetPlayerName();
	LoadScreenSaveGame->MapName = LoadSlot->GetMapName();
	LoadScreenSaveGame->MapAssetName = LoadSlot->MapAssetName;
	LoadScreenSaveGame->PlayerStartTag = LoadSlot->PlayerStartTag;
	LoadScreenSaveGame->SlotStatus = EMy_SaveSlotStatus::Taken;

	UGameplayStatics::SaveGameToSlot(LoadScreenSaveGame, LoadSlot->SlotName, LoadSlot->SlotIndex);
}

UMy_LoadScreenSaveGame* AMyGameModeBase::GetSaveSlotData(const FString& SlotName, int32 SlotIndex) const
{
	USaveGame* SaveGameObject = nullptr;
	if (UGameplayStatics::DoesSaveGameExist(SlotName, SlotIndex))
	{
		SaveGameObject = UGameplayStatics::LoadGameFromSlot(SlotName, SlotIndex);
	}
	else
	{
		SaveGameObject = UGameplayStatics::CreateSaveGameObject(LoadScreenSaveGameClass);
	}
	return Cast<UMy_LoadScreenSaveGame>(SaveGameObject);
}

UMy_LoadScreenSaveGame* AMyGameModeBase::RetrieveInGameSaveData()
{
	const UMy_AuraGameInstance* MyGameInstance = Cast<UMy_AuraGameInstance>(GetGameInstance());
	/* 没选档就进关卡（比如直接在编辑器里 Play），GI 里没槽位名，读不到东西 */
	if (!MyGameInstance || MyGameInstance->LoadSlotName.IsEmpty()) return nullptr;

	return GetSaveSlotData(MyGameInstance->LoadSlotName, MyGameInstance->LoadSlotIndex);
}

void AMyGameModeBase::SaveInGameProgressData(UMy_LoadScreenSaveGame* SaveObject)
{
	if (!IsValid(SaveObject)) return;

	UMy_AuraGameInstance* MyGameInstance = Cast<UMy_AuraGameInstance>(GetGameInstance());
	if (!MyGameInstance || MyGameInstance->LoadSlotName.IsEmpty()) return;

	/* 关键一步：写盘只解决「退出再进」，死亡重生在同一进程内，读的是 GI */
	MyGameInstance->PlayerStartTag = SaveObject->PlayerStartTag;

	UGameplayStatics::SaveGameToSlot(SaveObject, MyGameInstance->LoadSlotName, MyGameInstance->LoadSlotIndex);
}

void AMyGameModeBase::DeleteSlot(const FString& SlotName, int32 SlotIndex)
{
	/* DeleteGameInSlot 文件不存在时本来就返回 false，这里判断一下让意图更明确 */
	if (UGameplayStatics::DoesSaveGameExist(SlotName, SlotIndex))
	{
		UGameplayStatics::DeleteGameInSlot(SlotName, SlotIndex);
	}
}

void AMyGameModeBase::TravelToMap(UMy_MVVM_LoadSlot* Slot) const
{
	if (!IsValid(Slot)) return;

	/* 槽位里记的是显示名，用它去 Maps 表里换出真正的关卡资产 */
	const TSoftObjectPtr<UWorld>* Map = Maps.Find(Slot->GetMapName());
	if (Map && !Map->IsNull())
	{
		/* 第一个参数是 WorldContext，传 this 即可 */
		UGameplayStatics::OpenLevelBySoftObjectPtr(this, *Map);
		return;
	}

	/* 兜底：表里没这张图（比如 DefaultMapName 忘了配）就退回默认关卡，避免点 Play 没反应 */
	if (!DefaultMap.IsNull())
	{
		UGameplayStatics::OpenLevelBySoftObjectPtr(this, DefaultMap);
	}
}

FString AMyGameModeBase::GetMapNameFromMapAssetName(const FString& MapAssetName) const
{
	for (const TTuple<FString, TSoftObjectPtr<UWorld>>& Map : Maps)
	{
		if (Map.Value.ToSoftObjectPath().GetAssetName() == MapAssetName)
		{
			return Map.Key;
		}
	}
	return FString();
}

AActor* AMyGameModeBase::ChoosePlayerStart_Implementation(AController* Player)
{
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APlayerStart::StaticClass(), FoundActors);
	if (FoundActors.IsEmpty()) return nullptr;

	/* 期望的标记：GameInstance 里存的是玩家上次停留的存档点，读档 / 新建档时写入 */
	/* 为空说明这次不是从存档进来的，退回蓝图里配的默认标记 */
	FName DesiredTag = DefaultPlayerStartTag;
	if (const UMy_AuraGameInstance* MyGameInstance = Cast<UMy_AuraGameInstance>(GetGameInstance()))
	{
		if (!MyGameInstance->PlayerStartTag.IsNone())
		{
			DesiredTag = MyGameInstance->PlayerStartTag;
		}
	}

	AActor* DefaultTagActor = nullptr;
	for (AActor* Actor : FoundActors)
	{
		APlayerStart* PlayerStart = Cast<APlayerStart>(Actor);
		if (!PlayerStart) continue;

		if (!DesiredTag.IsNone() && PlayerStart->PlayerStartTag == DesiredTag)
		{
			return PlayerStart;
		}

		/* 顺手记下默认标记对应的点，作为第二顺位 */
		if (DefaultTagActor == nullptr && !DefaultPlayerStartTag.IsNone() && PlayerStart->PlayerStartTag == DefaultPlayerStartTag)
		{
			DefaultTagActor = PlayerStart;
		}
	}

	/* 一个都没匹配上：用默认标记的点，再不行用找到的第一个 */
	/* 不能返回 nullptr，那样玩家会掉到 WorldSettings 的位置（0,0,0） */
	return DefaultTagActor ? DefaultTagActor : FoundActors[0];
}

void AMyGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	/* 把默认地图登记进表里：DefaultMapName 就是它的显示名 */
	/* Maps 本身是 EditDefaultsOnly，蓝图里配的其它地图会在构造时就填好，这里只补默认图 */
	if (!DefaultMapName.IsEmpty() && !DefaultMap.IsNull())
	{
		Maps.Add(DefaultMapName, DefaultMap);
	}
}
