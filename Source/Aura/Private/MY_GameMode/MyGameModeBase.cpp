// Copyright ABiao


#include "My_GameMode/MyGameModeBase.h"

#include "GameFramework/PlayerStart.h"
#include "GameFramework/PlayerController.h"
#include "EngineUtils.h"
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
	LoadScreenSaveGame->PlayerLevel = LoadSlot->GetLevel();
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

	UWorld* World = GetWorld();
	if (!World) return;

	/* 槽位里记的是显示名，用它去 Maps 表里换出真正的关卡资产 */
	const TSoftObjectPtr<UWorld>* Map = Maps.Find(Slot->GetMapName());
	const TSoftObjectPtr<UWorld>& TargetMap = (Map && !Map->IsNull()) ? *Map : DefaultMap;
	if (TargetMap.IsNull()) return;

	const ENetMode NetMode = World->GetNetMode();

	// 单机：直接切，不需要任何网络参数
	if (NetMode != NM_ListenServer && NetMode != NM_DedicatedServer)
	{
		/* 单机没有 Host:Port 的概念，传完整包名用 absolute 语义最直接 */
		UGameplayStatics::OpenLevelBySoftObjectPtr(this, TargetMap, true);
		return;
	}

	/* 联机切图必须带 ?listen，否则新关卡不再监听端口，客户端连不回来 */
	const FString TravelURL = TargetMap.GetLongPackageName() + TEXT("?listen");

	/* 客户端必须收到「带主机地址」的目标，否则它不知道该连哪。
	 * 用 TRAVEL_Relative：客户端会保留当前连接的 127.0.0.1:17777，只换地图名。
	 * ?listen 是给服务器的，客户端带上没意义 */
	for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
	{
		if (APlayerController* PC = It->Get())
		{
			// 只处理远程玩家，主机自己不需要
			if (PC->GetNetConnection() != nullptr)
			{
				PC->ClientTravel(TargetMap.GetLongPackageName(), TRAVEL_Relative);
			}
		}
	}

	/* bAbsolute 必须是 false。TRAVEL_Relative 会把当前的 Host:Port
	 * （PIE 下是 127.0.0.1:17777）保留到新 URL 里，ServerTravel 内部发给客户端的
	 * NextURL.ToString() 才带得上地址。传 true 会得到没有主机的裸路径，
	 * 客户端收到后无处可连 —— 表现就是掉回主菜单 */
	World->ServerTravel(TravelURL, false);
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
