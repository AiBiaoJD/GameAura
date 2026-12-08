// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "My_GameMode/My_LoadScreenSaveGame.h"
#include "My_MVVM_LoadSlot.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FMy_SetWidgetSwitcherIndexSignature,int32, WidgetSwitcherIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FMy_EnableSelectSlotButtonSignature, bool, bEnable);
/**
 * 单个存档槽位的 ViewModel
 * 一个槽位一个实例，由 UMy_MVVM_LoadScreen::InitializeLoadSlots 创建
 * 上半部分是槽位身份和内部数据，private 里是真正驱动 UI 的显示字段
 */
UCLASS()
class AURA_API UMy_MVVM_LoadSlot : public UMVVMViewModelBase
{
	GENERATED_BODY()
public:

	/* 切页委托：由 ScreenVM 广播，槽位收到后切自己的 WidgetSwitcher */
	UPROPERTY(BlueprintAssignable)
	FMy_SetWidgetSwitcherIndexSignature OnSetWidgetSwitcherIndex;
	
	/* 按钮可用性委托：false = 已被选中（再点没意义），true = 可以改选我 */
	UPROPERTY(BlueprintAssignable)
	FMy_EnableSelectSlotButtonSignature OnEnableSelectSlotButton;
	
	/* 按当前存档状态广播切页，0=Vacant 1=EnterName 2=Taken */
	void InitializeSlot();

	/* 槽位身份：存档文件名，SaveGameToSlot 的第一个参数 */
	UPROPERTY()
	FString SlotName;

	/* 槽位身份：存档索引，SaveGameToSlot 的第二个参数，PC 上不影响文件路径 */
	UPROPERTY()
	int32 SlotIndex;

	/* 玩家名：写入时走 Setter，值变化会广播 FieldNotify 驱动 UI */
	void SetPlayerName(FString InPlayerName);
	FString GetPlayerName() const { return PlayerName; }

	/* 地图【显示名】，如 "Aura Village"：新建存档时从 GameMode 的 DefaultMapName 抄过来
	 * 读档时从 SaveGame 读回来，TravelToMap 用它查 Maps 表 */
	void SetMapName(FString InMapName);
	FString GetMapName() const { return MapName; }

	/* 等级：新建档固定 1 级，读档时从 SaveGame 的 PlayerLevel 读回来 */
	void SetLevel(int32 InLevel);
	int32 GetLevel() const { return Level; }

	/* 地图【资产名】，如 "AuraVillage"，界面不显示所以不需要 FieldNotify
	 * 目前只做 VM 和 SaveGame 之间的字段搬运，TravelToMap 实际查的是 MapName
	 * 留着是为了以后 Maps 表改成用资产名当 key 时直接能用 */
	UPROPERTY()
	FString MapAssetName;

	/* 出生点标记：新建档取 GameMode 的 DefaultPlayerStartTag，读档时从 SaveGame 读回来 */
	/* 决定进关卡后从哪个 PlayerStart 生成，界面不显示所以不需要 FieldNotify */
	UPROPERTY()
	FName PlayerStartTag = FName();

	/* 槽位状态：Vacant/EnterName/Taken，InitializeSlot 据此决定广播哪一页 */
	/* 和 SaveGame 里的同名字段对应，存盘时写出去，读档时读回来 */
	UPROPERTY()
	EMy_SaveSlotStatus SlotStatus = EMy_SaveSlotStatus::Vacant;

private:

	/* 存档内容：玩家名，界面不直接显示，靠 FieldNotify 通知绑定的 TextBlock */
	UPROPERTY(BlueprintReadWrite, FieldNotify, Setter, Getter, meta=(AllowPrivateAccess="true"))
	FString PlayerName;

	/* 存档内容：地图显示名，绑定到槽位页的地图 TextBlock 上 */
	UPROPERTY(BlueprintReadWrite, FieldNotify, Setter, Getter, meta=(AllowPrivateAccess="true"))
	FString MapName;

	/* 存档内容：玩家等级，绑定到槽位页的等级 TextBlock 上 */
	/* int32 绑到 TextBlock 时蓝图侧要用 Format Text 拼成字符串 */
	UPROPERTY(BlueprintReadWrite, FieldNotify, Setter, Getter, meta=(AllowPrivateAccess="true"))
	int32 Level = 1;
};
