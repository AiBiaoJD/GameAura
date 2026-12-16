// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "My_AbilitySystem/Data/My_LootTable.h"
#include "My_LootPickup.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UStaticMesh;
class UPrimitiveComponent;

/*
 * 通用掉落拾取物（材料的落地 Actor）
 *
 * 药水不用它 —— 药水沿用现有 My_AuraEffectActor 蓝图（碰到直接套 GE）。
 * 材料这类「只进背包、没有即时效果」的掉落用它：
 * 服务器 Spawn 后调用 InitPickup(物品行, 数量) → 玩家碰到 → 服务器入包 → 通知该客户端弹 Toast → 销毁。
 */
UCLASS()
class AURA_API AMy_LootPickup : public AActor
{
	GENERATED_BODY()

public:
	AMy_LootPickup();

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

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	/* 数据就绪/变化时触发（服务器 InitPickup 时、客户端收到复制时各调一次）：
	 * 蓝图里可以按 ItemId 换 Mesh / 图标 */
	UFUNCTION(BlueprintImplementableEvent, Category = "My_Loot|Pickup")
	void OnPickupDataChanged();

	UFUNCTION()
	void OnRep_ItemId();

	UFUNCTION()
	void OnPickupSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "My_Loot|Pickup")
	TObjectPtr<USphereComponent> PickupSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "My_Loot|Pickup")
	TObjectPtr<UStaticMeshComponent> PickupMesh;

	/* 服务器查物品表用的行句柄（不复制，客户端只需要 ItemId） */
	FDataTableRowHandle ItemRow;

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

	UFUNCTION()
	void OnRep_WorldMeshAsset();

	UFUNCTION()
	void OnRep_WorldScale();

	/* 把 WorldMeshAsset / WorldScale 应用到 PickupMesh 上（服务器 InitPickup 时、客户端收到复制时各调一次） */
	void ApplyPickupVisual();

	/* 生成后多久才允许被拾取（秒）：防止近战击杀时掉落物在脚边生成、瞬间被吸走看不见 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot|Pickup", meta = (ClampMin = "0.0"))
	float PickupDelay = 0.5f;

	/* 防止 overlap 触发两次重复入包 */
	bool bPickedUp = false;

	/* 允许被拾取的起始时间（InitPickup 时按 PickupDelay 算） */
	float PickupEnableTime = 0.f;
};
