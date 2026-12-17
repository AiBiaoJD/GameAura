// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerState.h"
#include "My_AuraPlayerState.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FMy_PlayerStateChangedSignature, int32 /*StateValue*/)

class UMy_LevelUpInfo;

/* 背包里的一格：物品 ID + 数量。
 * UHT 不支持复制 TMap（Replicated maps are not supported），所以用 TArray<FMy_InventoryEntry> 复制 */
USTRUCT(BlueprintType)
struct FMy_InventoryEntry
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "My_Loot")
	FName ItemId;

	UPROPERTY(BlueprintReadOnly, Category = "My_Loot")
	int32 Count = 0;
};

/*
 * 玩家状态（每个玩家一份，服务器和所有客户端都有；死亡重生不重建）
 *
 * 这个类按下面的分块看：
 *   1. 等级 / XP / 点数（复制属性 + 委托 + getter/setter）
 *   2. 背包（Inventory 数组 + AddItem / GetItemCount）
 *   3. GAS（ASC / AttributeSet + 初始化守卫）
 *   4. 升级通知（Client RPC）
 */
UCLASS()
class AURA_API AMy_AuraPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AMy_AuraPlayerState();

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	/* ==================== 3. GAS（ASC / AttributeSet） ==================== */

	//共有成员函数返回Protect/Private成员变量
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	UAttributeSet* GetAttributeSet() const;

	/* 服务器：属性 GE / 技能是否已经在这个 PlayerState 的 ASC 上初始化过。
	 * ASC 挂在 PlayerState 上，死亡重生只换 Pawn 不换 ASC —— 守卫必须放这里，
	 * 放 Pawn 上每次重生都是新对象，等于没有守卫 */
	bool bAttributesInitialized = false;
	bool bAbilitiesRestored = false;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UMy_LevelUpInfo> LevelUpInfo;

	/* ==================== 1. 等级 / XP / 点数 ==================== */

	/* 数值变化委托：本地广播，UI（Overlay / 菜单）订阅 */
	FMy_PlayerStateChangedSignature OnXPChanged;
	FMy_PlayerStateChangedSignature OnLevelChanged;

	/* 只在游戏内真正升级（AddToLevel）时广播。
	 * 读档走 SetLevel，不触发这个 —— 避免一进游戏就弹升级 UI */
	FMy_PlayerStateChangedSignature OnLevelUp;

	FMy_PlayerStateChangedSignature OnAttributePointChanged;
	FMy_PlayerStateChangedSignature OnSpellPointChanged;

	FORCEINLINE int32 GetPlayerLevel() const { return Level; }
	FORCEINLINE int32 GetXP() const { return XP; }
	FORCEINLINE int32 GetAttributePoint() const { return AttributePoint; }
	FORCEINLINE int32 GetSpellPoint() const { return SpellPoint; }

	/* Set：读档 / 初始化用，直接赋值不广播升级 */
	void SetXP(int32 number);
	void SetLevel(int32 number);
	void SetAttributePoint(int32 number);
	void SetSpellPoint(int32 number);

	/* Add：游戏内获得时用（AddToLevel 会广播 OnLevelUp） */
	void AddXP(int32 number);
	void AddToLevel(int32 number);
	void AddAttributePoint(int32 number);
	void AddSpellPoint(int32 number);

	/* 服务器告诉对应客户端「你升级了」。
	 * 委托是本地的、跨不了机器，远程客户端只能靠 RPC 收到通知 */
	UFUNCTION(Client, Reliable)
	void ClientNotifyLevelUp(int32 NewLevel);

	/* ==================== 2. 背包 ==================== */

	/* 背包：ItemId（= 物品表行名）-> 数量。只在服务器改，靠属性复制同步到客户端 */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "My_Loot")
	TArray<FMy_InventoryEntry> Inventory;

	/* 服务器：捡到东西时调用（客户端调用会被忽略） */
	UFUNCTION(BlueprintCallable, Category = "My_Loot")
	void AddItem(FName ItemId, int32 Count);

	/* 查询背包里某件物品有几个（没有返回 0） */
	UFUNCTION(BlueprintPure, Category = "My_Loot")
	int32 GetItemCount(FName ItemId) const;

protected:
	/* GAS 组件：ASC 挂在 PlayerState 上（重生只换 Pawn，ASC 不换） */
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	UPROPERTY()
	TObjectPtr<UAttributeSet> AttributeSet;

private:
	/* ==================== 1. 等级 / XP / 点数的复制属性 ==================== */

	UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_Level)
	int32 Level = 1;
	UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_XP)
	int32 XP;
	UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_AttributePoint)
	int32 AttributePoint;
	UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_SpellPoint)
	int32 SpellPoint;

	UFUNCTION()
	void OnRep_Level(int32 OldLevel);
	UFUNCTION()
	void OnRep_XP(int32 OldXP);
	UFUNCTION()
	void OnRep_AttributePoint(int32 OldAttributePoint);
	UFUNCTION()
	void OnRep_SpellPoint(int32 OldSpellPoint);
};
