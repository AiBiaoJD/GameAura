// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "My_AbilitySystem/Data/My_LootTable.h"
#include "My_LootPickup.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UStaticMesh;
class UMaterialInstanceDynamic;
class UPointLightComponent;
class UPrimitiveComponent;
class AMy_Aura_Controller;

/*
 * 通用掉落拾取物（材料的落地 Actor）
 *
 * 药水不用它 —— 药水沿用现有 My_AuraEffectActor 蓝图（碰到直接套 GE）。
 * 材料这类「只进背包、没有即时效果」的掉落用它：
 * 服务器 Spawn 后调用 InitPickup(物品行, 数量) → 玩家靠近 NearbySphere(500) 时登记进
 * 本地 Controller 的附近拾取列表（UI 显示图标/名字/数量）→ 碰到 PickupSphere(60) →
 * 服务器入包 → Destroy → 客户端 EndPlay 从列表移除。
 *
 * 这个类按下面的分块看：
 *   1. 公共接口（InitPickup / Getter / EndPlay）
 *   2. 组件（PickupSphere / PickupMesh / NearbySphere / BeamMesh / GlowLight）
 *   3. 复制数据（ItemId / Count / WorldMeshAsset / WorldScale / Rarity）
 *   4. 外观（ApplyPickupVisual / ApplyRarityVisual）
 *   5. 拾取逻辑（OnPickupSphereOverlap / PickupDelay）
 *   6. 附近列表登记（OnNearbyBeginOverlap / OnNearbyEndOverlap / NearbyController）
 *   7. 蓝图钩子（OnPickupDataChanged）
 */
UCLASS()
class AURA_API AMy_LootPickup : public AActor
{
	GENERATED_BODY()

public:
	AMy_LootPickup();

	/* ==================== 1. 公共接口 ==================== */

	/* 服务器生成后调用：写入「这是哪件物品、有几个」。客户端靠属性复制拿到 ItemId / Count */
	UFUNCTION(BlueprintCallable, Category = "My_Loot|Pickup")
	void InitPickup(const FDataTableRowHandle& InItemRow, int32 InCount);

	UFUNCTION(BlueprintPure, Category = "My_Loot|Pickup")
	FName GetItemId() const { return ItemId; }

	UFUNCTION(BlueprintPure, Category = "My_Loot|Pickup")
	int32 GetCount() const { return Count; }

	/* 物品表里对应的那一行（只在服务器有值；客户端只有 ItemId） */
	const FMy_ItemRow* GetItemRow() const;

	/* 显示名：物品表里有就用 DisplayName，没有就退回 ItemId */
	UFUNCTION(BlueprintPure, Category = "My_Loot|Pickup")
	FText GetDisplayName() const;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	/* ==================== 7. 蓝图钩子 ==================== */

	/* 数据就绪/变化时触发（服务器 InitPickup 时、客户端收到复制时各调一次）。
	 *
	 * 注意：目前没有任何蓝图实现它（外观已由 C++ 的 ApplyPickupVisual / ApplyRarityVisual 接管），
	 * 调用等于空函数。留着当扩展钩子：以后要给某个特定物品加专属表现（粒子 / 音效 / 头顶飘字 /
	 * 特殊光柱），在 My_BP_LootPickup 里实现这个事件，按 ItemId 做分支即可，不用改 C++。 */
	UFUNCTION(BlueprintImplementableEvent, Category = "My_Loot|Pickup")
	void OnPickupDataChanged();

	/* ==================== 2. 组件 ==================== */

	/* 拾取球（半径 60，只 Overlap Pawn）：玩家踩进来 → 服务器入包 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "My_Loot|Pickup")
	TObjectPtr<USphereComponent> PickupSphere;

	/* 地上显示的网格组件（网格和缩放由 ApplyPickupVisual 设置） */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "My_Loot|Pickup")
	TObjectPtr<UStaticMeshComponent> PickupMesh;

	/* 靠近检测球（半径 500，可在蓝图里调）：玩家进入范围就把自己登记到本地 Controller 的拾取列表；
	 * 只负责「显示列表」，真正的拾取还是 PickupSphere（60） */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "My_Loot|Pickup")
	TObjectPtr<USphereComponent> NearbySphere;

	/* 稀有度光柱：引擎圆柱 + 蓝图里配的 Additive 材质，颜色由 Rarity 决定 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "My_Loot|Pickup")
	TObjectPtr<UStaticMeshComponent> BeamMesh;

	/* 光柱的动态材质实例（改 Color 参数用，UPROPERTY 防 GC） */
	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> BeamMID;

	/* 地面光晕：照亮光柱脚下的地面，颜色在 ApplyRarityVisual 里按稀有度设置 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "My_Loot|Pickup")
	TObjectPtr<UPointLightComponent> GlowLight;

	/* ==================== 3. 复制数据（服务器设，客户端靠复制拿到） ==================== */

	/* 物品 ID（= 物品表行名），复制给客户端 */
	UPROPERTY(ReplicatedUsing = OnRep_ItemId, BlueprintReadOnly, Category = "My_Loot|Pickup")
	FName ItemId;

	/* 数量，复制给客户端 */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "My_Loot|Pickup")
	int32 Count = 1;

	/* 地上显示的网格：服务器从物品表 WorldMesh 读出来，再复制给客户端 */
	UPROPERTY(ReplicatedUsing = OnRep_WorldMeshAsset, BlueprintReadOnly, Category = "My_Loot|Pickup")
	TObjectPtr<UStaticMesh> WorldMeshAsset;

	/* 网格缩放：来自物品表 WorldScale，同样复制给客户端 */
	UPROPERTY(ReplicatedUsing = OnRep_WorldScale, BlueprintReadOnly, Category = "My_Loot|Pickup")
	float WorldScale = 1.f;

	/* 稀有度（决定光柱颜色），复制给客户端 */
	UPROPERTY(ReplicatedUsing = OnRep_Rarity, BlueprintReadOnly, Category = "My_Loot|Pickup")
	EMy_ItemRarity Rarity = EMy_ItemRarity::Common;

	UFUNCTION()
	void OnRep_ItemId();

	UFUNCTION()
	void OnRep_WorldMeshAsset();

	UFUNCTION()
	void OnRep_WorldScale();

	UFUNCTION()
	void OnRep_Rarity();

	/* ==================== 4. 外观（服务器 InitPickup 时、客户端 OnRep 时各调一次） ==================== */

	/* 把 Rarity 应用到光柱颜色/高度上 */
	void ApplyRarityVisual();

	/* 把 WorldMeshAsset / WorldScale 应用到 PickupMesh 上 */
	void ApplyPickupVisual();

	/* 生成后从空中落到地面的简单下落（两端各自按同一公式算，不靠位置复制） */
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	void StartFall();

	/* 下落动画状态 */
	bool bFalling = false;
	float FallStartTime = 0.f;
	float FallStartZ = 0.f;
	float FallGroundZ = 0.f;

	/* ==================== 5. 拾取逻辑 ==================== */

	/* 服务器查物品表用的行句柄（不复制，客户端只需要 ItemId） */
	FDataTableRowHandle ItemRow;

	/* 生成后多久才允许被拾取（秒）：防止近战击杀时掉落物在脚边生成、瞬间被吸走看不见 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot|Pickup", meta = (ClampMin = "0.0"))
	float PickupDelay = 0.5f;

	/* 防止 overlap 触发两次重复入包 */
	bool bPickedUp = false;

	/* 允许被拾取的起始时间（InitPickup 时按 PickupDelay 算） */
	float PickupEnableTime = 0.f;

	/* 拾取球 Overlap：服务器入包 + 销毁（客户端 Overlap 直接 return） */
	UFUNCTION()
	void OnPickupSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	/* ==================== 6. 附近列表登记 ==================== */

	/* 登记在哪个本地 Controller 的拾取列表里（销毁时好把自己移除） */
	TWeakObjectPtr<AMy_Aura_Controller> NearbyController;

	/* 玩家走进 NearbySphere(500)：本地 Controller → AddNearbyLoot */
	UFUNCTION()
	void OnNearbyBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	/* 玩家走出 NearbySphere(500)：本地 Controller → RemoveNearbyLoot */
	UFUNCTION()
	void OnNearbyEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
};
