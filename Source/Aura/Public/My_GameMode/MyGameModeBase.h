// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyGameModeBase.generated.h"

class UMy_LoadScreenSaveGame;
class UMy_MVVM_LoadSlot;
class UMy_AbilityInfo;
class UMy_CharacterClassInfo;
class UWorld;
class APawn;
class UDataTable;

/*
 * 主菜单和游戏内的 GameMode（只有服务器有）
 * 存档的读写都放在这里：VM 只管内存状态，真正碰磁盘的是这一层
 *
 * 这个类按下面的分块看：
 *   1. 默认配置（角色属性 / 技能信息 / 掉落表）
 *   2. 存档读写（槽位文件 + 游戏内进度 + 世界状态）
 *   3. 地图与出生点（默认地图 / 地图表 / 跳图 / PlayerStart）
 *   4. 死亡重生（RespawnDelay / ScheduleRespawn）
 */
UCLASS()
class AURA_API AMyGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	AMyGameModeBase();

	/* ==================== 1. 默认配置（DataAsset / DataTable） ==================== */

	UPROPERTY(EditDefaultsOnly, Category = "Character Class Defaults")
	TObjectPtr<UMy_CharacterClassInfo> CharacterClassInfo;

	UPROPERTY(EditDefaultsOnly, Category = "Ability Info Defaults")
	TObjectPtr<UMy_AbilityInfo> AbilityInfo;

	/* 怪物掉落表（My_DT_LootTable）：只有服务器 roll 掉落时查，所以留在 GameMode。
	 * 物品表（My_DT_Items）客户端也要读，放 AMy_GameState 上 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "My_Loot")
	TObjectPtr<UDataTable> LootTable;

	/* ==================== 2. 存档读写（服务器写磁盘） ==================== */

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UMy_LoadScreenSaveGame> LoadScreenSaveGameClass;

	/* 存盘：从 SlotVM 取数据填进 SaveGame 对象，再写磁盘 */
	void SaveSlotData(UMy_MVVM_LoadSlot* LoadSlot);

	/* 读档：有文件就读出来，没有就返回一个空的 SaveGame 对象（状态 Vacant） */
	UMy_LoadScreenSaveGame* GetSaveSlotData(const FString& SlotName, int32 SlotIndex) const;

	/* 游戏内读档：按 GameInstance 里记的槽位从磁盘取当前存档，没选档时返回 nullptr */
	UMy_LoadScreenSaveGame* RetrieveInGameSaveData();

	/* 游戏内写档：写回磁盘，同时把出生点标记同步进 GameInstance */
	/* 死亡重生不经过主菜单，拿不到新的标记，只能靠 GameInstance 记住 */
	void SaveInGameProgressData(UMy_LoadScreenSaveGame* SaveObject);

	/* 把当前关卡里实现了 IMy_SaveInterface 的 Actor 全部序列化进存档
	 * DestinationMapAssetName 非空时顺手改写「玩家停在哪张图」，切图前用 */
	void SaveWorldState(UWorld* World, const FString& DestinationMapAssetName = FString(""));

	/* 把存档里的世界数据写回当前关卡的 Actor：位置 + SaveGame 字段 + LoadActor 后处理
	 * 只在服务器跑，整关只执行一次（内部有幂等 guard） */
	void LoadWorldState(UWorld* World);

	/* 删除某个槽位的存档文件，文件不存在时静默返回 */
	static void DeleteSlot(const FString& SlotName, int32 SlotIndex);

	/* ==================== 3. 地图与出生点 ==================== */

	/* 地图显示名：给玩家看的名字（如 "Aura Village"），不是资产名，读档界面显示的就是它 */
	UPROPERTY(EditDefaultsOnly, Category = "Map Defaults")
	FString DefaultMapName;

	/* 新建存档 / 点 Play 时进入的主关卡 */
	UPROPERTY(EditDefaultsOnly, Category = "Map Defaults")
	TSoftObjectPtr<UWorld> DefaultMap;

	/* 新档的默认出生点标记：关卡里的 PlayerStart 要配同名 Tag，匹配不到时也退回它 */
	UPROPERTY(EditDefaultsOnly, Category = "Map Defaults")
	FName DefaultPlayerStartTag;

	/* 显示名 -> 关卡资产。BeginPlay 会把 DefaultMap 以 DefaultMapName 为 key 塞进来，
	   蓝图里还可以再加别的关卡（如 "Dungeon" -> 地下城关卡），TravelToMap 靠槽位的地图名在这里查资产 */
	UPROPERTY(EditDefaultsOnly, Category = "Map Defaults")
	TMap<FString, TSoftObjectPtr<UWorld>> Maps;

	/* 按槽位记录的地图名跳到对应关卡。关卡切换是异步的，这个 GameMode 在之后会被销毁 */
	void TravelToMap(UMy_MVVM_LoadSlot* Slot) const;

	/* 资产名 -> 显示名：在世界里换图后存盘时，把当前关卡的资产名反查成玩家看到的显示名 */
	FString GetMapNameFromMapAssetName(const FString& MapAssetName) const;

	/* 按 PlayerStart 的 Tag 选出生点（读档时用槽位里记的 PlayerStartTag） */
	virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;

	/* ==================== 4. 死亡重生 ==================== */

	/* 死亡到重生的间隔（秒）。死亡提示的停留时间也读这个值。
	 * EditAnywhere + BlueprintReadWrite：蓝图类默认值、关卡里的 GameMode 覆盖、蓝图图表里都能改，不用碰 C++ */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Respawn")
	float RespawnDelay = 5.f;

	/* 服务器：玩家死亡后延时重生 —— 断开并销毁旧 Pawn，RestartPlayer 回到存档点 */
	void ScheduleRespawn(APawn* DeadPawn);

protected:
	/* ==================== 生命周期 ==================== */

	virtual void BeginPlay() override;

	/* LoadWorldState 的幂等标记：服务器上每个玩家 Possess 都会走到那里，
	 * 第二次进来会把玩家刚踩亮、还没存盘的 Checkpoint 回滚成存档里的旧状态 */
	bool bWorldStateLoaded = false;
};
