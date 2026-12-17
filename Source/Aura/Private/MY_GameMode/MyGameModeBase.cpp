// Copyright ABiao


#include "My_GameMode/MyGameModeBase.h"

#include "GameFramework/PlayerStart.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "EngineUtils.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"
#include "My_GameMode/My_AuraGameInstance.h"
#include "My_GameMode/My_GameState.h"
#include "My_GameMode/My_LoadScreenSaveGame.h"
#include "My_Controler/My_Aura_Controller.h"
#include "My_Interraction/My_SaveInterface.h"
#include "My_UI/ViewModel/My_MVVM_LoadSlot.h"
#include "Serialization/MemoryReader.h"
#include "Serialization/MemoryWriter.h"
#include "Serialization/ObjectAndNameAsStringProxyArchive.h"

AMyGameModeBase::AMyGameModeBase()
{
	/* 默认用 My_GameState；MY_BP_AuraGameMode 的类默认值里把 Game State Class 改成 BP_MyGameState（它填了 ItemTable） */
	GameStateClass = AMy_GameState::StaticClass();
}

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

void AMyGameModeBase::SaveWorldState(UWorld* World, const FString& DestinationMapAssetName)
{
	if (!IsValid(World)) return;

	UMy_LoadScreenSaveGame* SaveGame = RetrieveInGameSaveData();
	if (SaveGame == nullptr) return;

	/* 关卡资产名，如 "AuraVillage"。PIE 下会带 UEDPIE_0_ 前缀，不去掉的话
	 * 编辑器里存的档打包后对不上，读档时按名字找不到这条记录 */
	FString WorldName = World->GetMapName();
	WorldName.RemoveFromStart(World->StreamingLevelsPrefix);

	/* 切图前调用时会传目的地，把「玩家停在哪张图」改成目的地。
	 * 它和下面那条 SavedMap 记录是两回事：
	 *   MapAssetName（这里改的）= 玩家接下来要去哪，死亡重生 OpenLevel 用它
	 *   SavedMap（下面存的）    = 当前这张图长什么样，按 WorldName 索引 */
	if (!DestinationMapAssetName.IsEmpty())
	{
		SaveGame->MapAssetName = DestinationMapAssetName;
		SaveGame->MapName = GetMapNameFromMapAssetName(DestinationMapAssetName);
	}

	/* 第一次进这张图：先建一条空记录，下面直接往里面填 */
	if (!SaveGame->HasMap(WorldName))
	{
		FMy_SavedMap NewSavedMap;
		NewSavedMap.MapAssetName = WorldName;
		SaveGame->SavedMaps.Add(NewSavedMap);
	}

	/* 拿引用而不是副本：改完不用再手动写回数组（教程那边拿的是副本，很容易忘） */
	FMy_SavedMap* SavedMap = SaveGame->SavedMaps.FindByPredicate(
		[&WorldName](const FMy_SavedMap& Map) { return Map.MapAssetName == WorldName; });
	if (SavedMap == nullptr) return;

	/* 每次全量重写：踩一次存档点就重扫一遍全关卡 */
	SavedMap->SavedActors.Empty();

	for (AActor* Actor : TActorRange<AActor>(World))
	{
		if (!IsValid(Actor) || !Actor->Implements<UMy_SaveInterface>()) continue;

		FMy_SavedActor SavedActor;
		SavedActor.ActorName = Actor->GetFName();
		SavedActor.Transform = Actor->GetTransform();

		/* ArIsSaveGame 只放行 UPROPERTY(SaveGame) 的字段。
		 * 忘了设会把整个 Actor（含所有组件指针）写进去，存档从几十字节涨到几 KB */
		FMemoryWriter Writer(SavedActor.Bytes, true);
		FObjectAndNameAsStringProxyArchive Archive(Writer, false);
		Archive.ArIsSaveGame = true;
		Actor->Serialize(Archive);

		SavedMap->SavedActors.Add(MoveTemp(SavedActor));
	}

	SaveInGameProgressData(SaveGame);
}

void AMyGameModeBase::LoadWorldState(UWorld* World)
{
	/* 服务器上每个玩家 Possess 都会走到这里，只认第一次 */
	if (bWorldStateLoaded) return;
	if (!IsValid(World)) return;

	UMy_LoadScreenSaveGame* SaveGame = RetrieveInGameSaveData();
	if (SaveGame == nullptr) return;

	/* 先置位再判断：新档没有世界数据可读，但也不能让后面每次 Possess 都重进一遍 */
	bWorldStateLoaded = true;

	/* 判断依据是「有没有写过世界状态」，不是「有没有存过玩家进度」。
	 * bFirstTimeLoadIn 只有主机踩存档点才会置 false，而客户端碰箱子 / 存档点时
	 * SaveWorldState 已经把 SavedMaps 写好了 —— 用前者判断会把客户端的行为一起挡掉 */
	if (SaveGame->SavedMaps.IsEmpty()) return;

	FString WorldName = World->GetMapName();
	WorldName.RemoveFromStart(World->StreamingLevelsPrefix);

	const FMy_SavedMap* SavedMap = SaveGame->SavedMaps.FindByPredicate(
		[&WorldName](const FMy_SavedMap& Map) { return Map.MapAssetName == WorldName; });
	if (SavedMap == nullptr) return;

	for (AActor* Actor : TActorRange<AActor>(World))
	{
		if (!IsValid(Actor) || !Actor->Implements<UMy_SaveInterface>()) continue;

		const FName ActorName = Actor->GetFName();
		const FMy_SavedActor* SavedActor = SavedMap->SavedActors.FindByPredicate(
			[ActorName](const FMy_SavedActor& Candidate) { return Candidate.ActorName == ActorName; });

		/* 存档里没这个 Actor：它是存档之后才出现的（或运行时 Spawn 的），保持原样 */
		if (SavedActor == nullptr) continue;

		if (IMy_SaveInterface::Execute_ShouldLoadTransform(Actor))
		{
			Actor->SetActorTransform(SavedActor->Transform);
		}

		/* Bytes 为空说明这个 Actor 一个 SaveGame 字段都没标，没有可恢复的数据 */
		if (SavedActor->Bytes.Num() > 0)
		{
			FMemoryReader Reader(SavedActor->Bytes);
			FObjectAndNameAsStringProxyArchive Archive(Reader, false);
			Archive.ArIsSaveGame = true;
			Actor->Serialize(Archive);
		}

		/* 数据已经回到成员变量上，让 Actor 自己决定怎么表现（Checkpoint 点亮、门打开） */
		IMy_SaveInterface::Execute_LoadActor(Actor);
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

void AMyGameModeBase::ScheduleRespawn(APawn* DeadPawn)
{
	/* 客户端没有 GameMode 实例，这里再挡一次是给误调兜底 */
	if (!HasAuthority() || !IsValid(DeadPawn)) return;

	AController* DeadController = DeadPawn->GetController();
	if (DeadController == nullptr) return;

	/* 死亡提示归 UI 层：和伤害数字一样由 Controller 的 Client RPC 负责，只发给死者的客户端 */
	if (AMy_Aura_Controller* AuraController = Cast<AMy_Aura_Controller>(DeadController))
	{
		AuraController->ClientShowDeathUI(RespawnDelay);
	}

	/* 计时器放 GameMode 不放 Pawn：Pawn 在延时期间会被销毁，绑在它身上的计时器会被一起取消。
	 * 捕弱引用而不是裸指针：5 秒内对象万一没了，裸指针就悬空了 */
	TWeakObjectPtr<AController> WeakController(DeadController);
	TWeakObjectPtr<APawn> WeakPawn(DeadPawn);

	FTimerHandle RespawnTimerHandle;
	GetWorldTimerManager().SetTimer(RespawnTimerHandle, FTimerDelegate::CreateWeakLambda(this,
		[this, WeakController, WeakPawn]()
		{
			AController* Controller = WeakController.Get();
			if (Controller == nullptr) return;

			/* 先断开控制再销毁旧 Pawn：RestartPlayer 只负责生成新的，不会收拾旧的布娃娃 */
			if (APawn* OldPawn = WeakPawn.Get())
			{
				Controller->UnPossess();
				OldPawn->Destroy();
			}

			/* StartSpot 是登录时 UpdatePlayerStartSpot 写下的开局出生点，之后一直不清。
			 * FindPlayerStart 里 ShouldSpawnAtStartSpot 看到它非空就直接返回，ChoosePlayerStart
			 * 根本不会被调用 —— 不清掉的话重生会回到开局点而不是最近的存档点 */
			Controller->StartSpot = nullptr;

			/* 引擎标准重生入口：FindPlayerStart → ChoosePlayerStart 按 GameInstance 里的
			 * PlayerStartTag 挑存档点 → 生成新 Pawn → Possess → PossessedBy 里 LoadProgress 读档。
			 * 世界状态不重读（bWorldStateLoaded 已经是 true），所以世界停在死亡那一刻 */
			RestartPlayer(Controller);
		}), RespawnDelay, false);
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
