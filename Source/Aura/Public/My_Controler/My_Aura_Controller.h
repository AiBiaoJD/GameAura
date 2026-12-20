// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputMappingContext.h"
#include "Components/SplineComponent.h"
#include "Aura/Public/My_AbilitySystem/My_AuraAbilitySystemComponent.h"
#include "My_Input/My_AuraInputConfig.h"
#include "My_Aura_Controller.generated.h"


class AMy_MagicCircle;
class UMaterialInterface;
class UNiagaraSystem;
class UDamageTextComponent;
class UMy_DamageTextComponent;
class IMy_Enemy_Interface;
class IMy_HighlightInterface;
class AMy_LootPickup;
class UTexture2D;

/*
 * 附近拾取列表的一条：UI 要显示的东西都解析好了（名字/图标/稀有度颜色/数量）
 * 数据来源是「附近还在地上的掉落物 Actor」，不是拾取事件 —— 所以捡之前就能看到
 */
USTRUCT(BlueprintType)
struct FMy_NearbyLootEntry
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "My_Loot")
	FName ItemId;

	UPROPERTY(BlueprintReadOnly, Category = "My_Loot")
	FText DisplayName;

	UPROPERTY(BlueprintReadOnly, Category = "My_Loot")
	int32 Count = 1;

	UPROPERTY(BlueprintReadOnly, Category = "My_Loot")
	FLinearColor RarityColor = FLinearColor::White;

	UPROPERTY(BlueprintReadOnly, Category = "My_Loot")
	TObjectPtr<UTexture2D> Icon = nullptr;

	UPROPERTY(BlueprintReadOnly, Category = "My_Loot")
	float Distance = 0.f;
};

/*
 * 捡到物品时推给 UI 的一条（左侧「获得」提示用）
 * 和 FMy_NearbyLootEntry 字段一样但不带 Distance：附近列表是「世界状态快照」，这个是「一次获得事件」
 */
USTRUCT(BlueprintType)
struct FMy_ItemGainEntry
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "My_Loot")
	FName ItemId;

	UPROPERTY(BlueprintReadOnly, Category = "My_Loot")
	FText DisplayName;

	UPROPERTY(BlueprintReadOnly, Category = "My_Loot")
	int32 Count = 1;

	UPROPERTY(BlueprintReadOnly, Category = "My_Loot")
	FLinearColor RarityColor = FLinearColor::White;

	UPROPERTY(BlueprintReadOnly, Category = "My_Loot")
	TObjectPtr<UTexture2D> Icon = nullptr;
};

/*
 * 玩家控制器
 *
 * 这个类目前承担 7 块职责，代码里按下面的分块注释找对应位置：
 *   1. 玩家输入（Enhanced Input：移动 / Shift）
 *   2. Ability 输入转发（InputConfig → ASC）
 *   3. 鼠标射线与高亮（CursorTrace / 高亮 / 光标显隐）
 *   4. 点击移动（ClickToMove：短按寻路 / 长按直走）
 *   5. 技能指示器（MagicCircle：贴地圆环）
 *   6. 网络通知（Client RPC：伤害数字 / 死亡 UI）
 *   7. 附近拾取列表（掉落物靠近时登记 → 推给 UI）
 */
UCLASS()
class AURA_API AMy_Aura_Controller : public APlayerController
{
	GENERATED_BODY()

public:
	AMy_Aura_Controller();
	virtual void PlayerTick(float DeltaTime) override;

	/* ==================== 6. 网络通知（Client RPC，只发给拥有者客户端） ==================== */

	UFUNCTION(Client, Reliable)
	void ClientShowDamageNum(float DamageAmount, ACharacter* TargetCharacter, bool IsBlockedHit, bool IsCriticalHit);

	/* 死亡提示：Client RPC 只在拥有者客户端执行（主机自己就是本机），不会发给别人 */
	UFUNCTION(Client, Reliable)
	void ClientShowDeathUI(float Duration);

	/* 捡到物品：服务器入包成功后调用，只通知捡到的那个客户端（左侧「获得」提示） */
	UFUNCTION(Client, Reliable)
	void ClientNotifyItemGained(FName ItemId, int32 Count);

	/* ==================== 7. 附近拾取列表（由 AMy_LootPickup 的 NearbySphere 触发） ==================== */

	/* 掉落物靠近时自己登记进来（本地 Controller 算，不走 RPC） */
	UFUNCTION(BlueprintCallable, Category = "My_Loot")
	void AddNearbyLoot(AMy_LootPickup* Pickup);

	UFUNCTION(BlueprintCallable, Category = "My_Loot")
	void RemoveNearbyLoot(AMy_LootPickup* Pickup);

	/* 重新整理附近列表（清失效、查表、按距离排序）并通知蓝图 */
	UFUNCTION(BlueprintCallable, Category = "My_Loot")
	void RefreshNearbyLoot();

	/* ==================== 5. 技能指示器（MagicCircle，贴地圆环） ==================== */

	UFUNCTION(BlueprintCallable)
	void ShowMagicCircle(UMaterialInterface* DecalMaterial = nullptr);
	UFUNCTION(BlueprintCallable)
	void HideMagicCircle();

protected:
	/* 生命周期 / 输入绑定（SetupInputComponent 里绑 Enhanced Input） */
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	/* 蓝图实现：创建并显示死亡提示（MY_BP_AuraController 里接） */
	UFUNCTION(BlueprintImplementableEvent)
	void OnDeathUI(float Duration);

	/* 蓝图实现：附近拾取列表变了（走近 / 捡走 / 走远），按 Entries 重建列表 UI */
	UFUNCTION(BlueprintImplementableEvent, Category = "My_Loot")
	void OnNearbyLootChanged(const TArray<FMy_NearbyLootEntry>& Entries);

	/* 蓝图实现：本地玩家捡到了物品（左侧「获得」提示加一行） */
	UFUNCTION(BlueprintImplementableEvent, Category = "My_Loot")
	void OnItemGained(const FMy_ItemGainEntry& Entry);

private:
	/* ==================== 1. 玩家输入（Enhanced Input） ====================
	 * AuraContext 在 BeginPlay 里注册到 EnhancedInputLocalPlayerSubsystem；
	 * MoveAction / ShiftAction 在 SetupInputComponent 里绑定到下面三个回调
	 */

	UPROPERTY(EditAnywhere, Category = "My_Input")
	TObjectPtr<UInputMappingContext> AuraContext;

	UPROPERTY(EditAnywhere, Category = "My_Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditAnywhere, Category = "My_Input")
	TObjectPtr<UInputAction> ShiftAction;

	/* Shift 按住状态：AbilityInputTagHeld / Released 里决定左键是「技能」还是「移动」 */
	bool bShiftKeyDown = false;

	void Move(const FInputActionValue& InputActionValue);
	void ShiftPressed() { bShiftKeyDown = true; };
	void ShiftRelease() { bShiftKeyDown = false; };

	/* ==================== 2. Ability 输入转发 ====================
	 * SetupInputComponent 里用 BindAbilityAction 把 InputConfig 里的标签绑到下面三个回调，
	 * 回调里再转发给 ASC（GetAuraASC()->AbilityInputTagXxx）
	 */

	UPROPERTY(EditAnywhere, Category = "My_Input")
	TObjectPtr<UMy_AuraInputConfig> InputConfig;

	/* 缓存的 ASC（挂在 Pawn 上），GetAuraASC 里只 Cast 一次 */
	UPROPERTY()
	TObjectPtr<UMy_AuraAbilitySystemComponent> AuraAbilitySystemComponent;

	UMy_AuraAbilitySystemComponent* GetAuraASC();

	void AbilityInputTagPressed(FGameplayTag InputTag);
	void AbilityInputTagHeld(FGameplayTag InputTag);
	void AbilityInputTagReleased(FGameplayTag InputTag);

	/* ==================== 3. 鼠标射线 / 高亮 / 光标显隐 ====================
	 * PlayerTick 每帧调 CursorTrace：发两条射线 + 两个接口判定
	 */

	void CursorTrace();

	FHitResult CursorHit;         // 高亮 / 光标判定 / 点击移动用：ECC_Visibility，能打到敌人
	FHitResult MagicCircleHit;    // 圆环定位用：My_ExcludePlayer，穿过角色直接打地面

	/* 光标 / 技能判定：鼠标下是不是敌人。决定光标显隐、LMB 是攻击还是移动 */
	IMy_Enemy_Interface* ThisActor = nullptr;

	/* 高亮判定：鼠标下是不是可高亮物体（敌人、存档点、传送门）。和上面那个完全独立 */
	IMy_HighlightInterface* ThisHighlightActor = nullptr;

	/* 高亮状态的唯一入口：目标变了才动组件，每帧调用无害 */
	void UpdateHighlight(IMy_HighlightInterface* NewActor);

	/* 鼠标光标显隐：默认显示，只有鼠标停在敌人身上才隐藏；跟具体技能无关 */
	void UpdateMouseCursor(bool bOverEnemy);

	UPROPERTY(EditDefaultsOnly, Category = "My_Mouse")
	bool bHideCursorOnEnemy = true; // 总开关，关掉就永不隐藏光标

	// 我上次的意图（true = 我想藏）。只在意图翻转时才写 bShowMouseCursor，
	// 避免每帧覆盖 UI 那边设置的光标状态
	bool bCursorHiddenByMe = false;

	/* ==================== 4. 点击移动（ClickToMove） ====================
	 * 左键短按地面 → 寻路生成 Spline → PlayerTick 里 AutoRun 沿 Spline 移动；
	 * 左键长按地面 → AbilityInputTagHeld 里直接朝光标方向走
	 */

	FVector CachedDestination = FVector::Zero();   // 当前移动目标点（短按寻路 / 长按移动共用）
	float FollowTime = 0.f;                        // 左键长按计时，判断短按 / 长按
	bool bAutoRunning = false;                     // 是否正在沿 Spline 自动寻路
	bool bTargeting = false;                       // 按下左键时鼠标是否在敌人身上（旧逻辑保留）
	float ShortPressThreshold = 0.5f;              // 短按的阈值（秒）

	UPROPERTY(EditDefaultsOnly)
	float AutoRunningAcceptanceRadius = 50.0f;     // 自动寻路停止距离
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USplineComponent> Spline;           // 寻路路径点（AutoRun 沿它走）
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UNiagaraSystem> ClickedNiagaraSystem; // 点击移动落地点的特效

	void AutoRun();

	/* ==================== 6. 伤害数字（网络通知的表现层） ==================== */

	/* 伤害飘字组件类：ClientShowDamageNum 里动态 NewObject 出来挂到目标身上 */
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UMy_DamageTextComponent> DamageTextComponentClass;

	/* ==================== 5. 技能指示器（MagicCircle，贴地圆环） ====================
	 * ShowMagicCircle / HideMagicCircle 由 GA 通过角色接口调过来；
	 * PlayerTick 里 UpdateMagicCircleLocation 用 MagicCircleHit 更新位置
	 */

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<AMy_MagicCircle> MagicCircleClass; // 存 BP_MagicCircle 这个 UClass（图纸）

	UPROPERTY()
	TObjectPtr<AMy_MagicCircle> MagicCircle; // 存 Spawn 出来的那一个实例（实物）

	void UpdateMagicCircleLocation();

	/* ==================== 7. 附近拾取列表 ====================
	 * 当前范围内登记过的掉落物（弱引用，不拥有）；
	 * RefreshNearbyLoot 遍历它查表整理后推给蓝图
	 */
	UPROPERTY()
	TArray<TWeakObjectPtr<AMy_LootPickup>> NearbyLootActors;

	/* 查物品表把一条展示条目的名字 / 稀有度色 / 图标填好（附近列表与获得提示共用） */
	void FillItemDisplayInfo(FName ItemId, FText& OutDisplayName, FLinearColor& OutRarityColor, TObjectPtr<UTexture2D>& OutIcon) const;
};
