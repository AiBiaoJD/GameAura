// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "My_GameMode/My_LoadScreenSaveGame.h"  // FMy_SavedAbility
#include "My_AuraAbilitySystemComponent.generated.h"

class UMy_AbilityInfo;

/* ===== 委托类型 =====
 * 全部是【进程内】的订阅列表，不跨网络。
 * 真正跨网络的只有 3 个 RPC（Multicast/Client/Client）+ 1 个属性复制（ActivePassiveTags）。
 */

/** 捡到物品等 GE 施加后，把 AssetTags 送给 UI 显示提示条 */
DECLARE_MULTICAST_DELEGATE_OneParam(FMy_EffectAssetTagsSignature, const FGameplayTagContainer& /*AssetTags*/)

/** 技能列表就绪：服务器发放完毕 / 客户端首次复制。消费者：Overlay 图标、服务器侧被动对账 */
DECLARE_MULTICAST_DELEGATE(FMy_AbilityGivenSignature);

/** 遍历技能用的单播，不算事件 */
DECLARE_DELEGATE_OneParam(FMy_ForEachAbilitySignature, const FGameplayAbilitySpec&);

/** 某个技能的 Status 变了，由 ClientUpdateAbilityStatus 触发，只刷 SpellMenu 的技能球 */
DECLARE_MULTICAST_DELEGATE_ThreeParams(FMy_AbilityStatusChangedSignature, const FGameplayTag& /*AbilityTags*/, const FGameplayTag& /*StatusTag*/, int32 /*AbilityLeve*/)

/** 装配完成回执，由 ClientEquipAbility 触发，参数带 PreSlot 让 UI 清旧槽 + 填新槽 */
DECLARE_MULTICAST_DELEGATE_FourParams(FMy_AbilityEquippedSignature, const FGameplayTag& /*AbilityTags*/, const FGameplayTag& /*StatusTags*/, const FGameplayTag& /*Slot*/, const FGameplayTag& /*PreSlot*/)

/** 仅服务器：通知正在跑的被动 GA 自己 EndAbility（被顶掉槽位时必须停） */
DECLARE_MULTICAST_DELEGATE_OneParam(FMy_DeactivatePassiveAbilitySignature, const FGameplayTag& /*AbilityTags*/);

/** 被动光环亮 / 灭，由 MulticastActivatePassiveEffect 触发，订阅者是 PassiveNiagaraComponent */
DECLARE_MULTICAST_DELEGATE_TwoParams(Fmy_ActivatePassiveAbilitySignature, const FGameplayTag& /*AbilityTags*/, bool /*bActivate*/);

/*
 * 玩家技能系统组件（ASC）：挂在 PlayerState 上，负责技能发放 / 输入转发 / 存档 / 槽位装配 / 属性点
 *
 * 这个类按下面的分块看：
 *   1. 委托类型（文件顶部 DECLARE_*）与委托成员
 *   2. 技能发放（开局主动 / 被动 + 就绪标记 bStartupAbilityGiven）
 *   3. 存档读写（SaveAbilitiesTo / AddCharacterAbilitiesFromSaveData）
 *   4. 输入转发（AbilityInputTagPressed / Held / Released）
 *   5. 技能查询（ForEachAbility / Tag 工具函数）
 *   6. 槽位管理（查询 / ClearSlot / AssignSlotToAbility / ClearAbilitiesOfSlot）
 *   7. 属性点与 SpellMenu（UpgradeAttribute / ServerSpendSpellPoints / UpdateAbilityStatuses）
 *   8. 装备与被动特效（ServerEquipAbility / ClientEquipAbility / MulticastActivatePassiveEffect）
 *   9. 复制 / RPC 回调（OnRep_ActivateAbilities / ClientEffectApplied / ClientUpdateAbilityStatus）
 */
UCLASS()
class AURA_API UMy_AuraAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	UMy_AuraAbilitySystemComponent();

	void AbilityActorInfoSet();

	/* ==================== 1. 委托成员（进程内订阅） ==================== */

	/** 捡到物品等 GE 施加后，把 AssetTags 送给 UI 显示提示条 */
	FMy_EffectAssetTagsSignature EffectAssetTags;

	/** 技能列表就绪（服务器发放完 / 客户端首次复制）。
	 *  消费者：Overlay 图标重建、服务器侧被动对账（ActivateIfEquipped） */
	FMy_AbilityGivenSignature OnAbilityGiven;

	/** 某个技能的 Status 变了（Eligible / Unlocked / Equipped），只刷 SpellMenu 技能球 */
	FMy_AbilityStatusChangedSignature OnAbilityStatusChanged;

	/** 装配完成回执，参数带 PreSlot（旧槽），UI 才能清一个 + 填一个 */
	FMy_AbilityEquippedSignature OnAbilityEquipped;

	/** 仅服务器：通知正在跑的被动 GA 自己 EndAbility，避免"看不见但还在生效" */
	FMy_DeactivatePassiveAbilitySignature OnDeactivatePassiveAbility;

	/** 被动光环亮 / 灭，由 MulticastActivatePassiveEffect 触发 */
	Fmy_ActivatePassiveAbilitySignature OnActivatePassiveAbility;

	/* ==================== 2. 技能发放 ==================== */

	/** 【服务器】发放开局主动技能：状态直接标 Equipped，槽位来自 StartUpInputTag。
	 *  注意：本函数不置 bStartupAbilityGiven、不广播 —— 由调用方在两个发放函数之后统一做 */
	void AddCharacterAbilitiesFromASC(const TArray<TSubclassOf<UGameplayAbility>>& StartupAbility);

	/** 【服务器】发放开局被动：状态 Equipped 但【没有槽位】，玩家要自己拖进槽。
	 *  用 GiveAbility + TryActivateAbility，不用 GiveAbilityAndActivateOnce
	 *  （后者会打 RemoveAfterActivation，被动被顶掉 EndAbility 时 Spec 会被引擎删掉） */
	void AddCharacterPassiveAbilitiesFromASC(const TArray<TSubclassOf<UGameplayAbility>>& StartupPassiveAbility);

	/** 【服务器】补发"技能树外的常驻主动能力"（闪避这类）：不进 AbilityInfo、不进存档，
	 *  读档后不会从 SavedAbilities 恢复，所以每次 Possess 都要对一遍账。
	 *  按类去重：已经给了的（新游戏开局给的 / 存档恢复的）直接跳过，不会给双份 */
	void AddAlwaysGivenActives(const TArray<TSubclassOf<UGameplayAbility>>& Actives);

	/** 技能列表是否已就绪。Overlay 图标和服务器侧被动对账都拿它当门禁。
	 *  服务器：发放完主动 + 被动后置 true；客户端：OnRep_ActivateAbilities 首次进来时置 true */
	bool bStartupAbilityGiven = false;

	/* ==================== 3. 存档读写 ==================== */

	/** 【存档·写】把当前技能压成 Tag 列表（AbilityTag / 槽位 / 状态 / 等级）。
	 *  两道过滤：没有 My_Abilities.* Tag 的、AbilityInfo 查不到 Class 的，都不存 */
	void SaveAbilitiesTo(TArray<FMy_SavedAbility>& OutSavedAbilities);

	/** 【存档·读】按存档的 Tag 反查 AbilityClass 重建 Spec，再按类型分流：
	 *  被动且已装备 → GiveAbility + TryActivateAbility + Multicast(true)
	 *  其它        → 只 GiveAbility
	 *  末尾补常驻被动，然后置 bStartupAbilityGiven 并广播 OnAbilityGiven。
	 *  注意：不能和 AddCharacterAbilitiesFromASC 同时调（GAS 不去重，给两次翻倍） */
	void AddCharacterAbilitiesFromSaveData(const TArray<FMy_SavedAbility>& SavedAbilities, const TArray<TSubclassOf<UGameplayAbility>>& AlwaysGivenPassives);

	/* ==================== 4. 输入转发（PlayerController → ASC） ==================== */

	// PlayerController激活能力
	void AbilityInputTagPressed(const FGameplayTag InputTag);
	void AbilityInputTagHeld(const FGameplayTag InputTag);
	void AbilityInputTagReleased(const FGameplayTag InputTag);

	/* 输入缓冲窗口（秒）：按下瞬间放不出来时记下这次输入，窗口内每帧重试，能激活就补发。
	 * 只对 GA 上开了 bEnableInputBuffer 的技能生效；单个技能可用 InputBufferWindowOverride 覆盖 */
	UPROPERTY(EditDefaultsOnly, Category = "My_Ability|Input")
	float InputBufferWindow = 0.15f;

	/** 清掉已记录的缓冲输入 */
	void ClearBufferedInput();

	/* ==================== 5. 技能查询 ==================== */

	// 一个委托激活所有能力的回调函数,传递Abilityinfo
	void ForEachAbility(const FMy_ForEachAbilitySignature& Delegate);
	static FGameplayTag GetAbilityTagFromAbilitySpec(const FGameplayAbilitySpec& AbilitySpec);
	static FGameplayTag GetInputTagFromAbilitySpec(const FGameplayAbilitySpec& AbilitySpec);
	static FGameplayTag GetStatusTagFromAbilitySpec(const FGameplayAbilitySpec& AbilitySpec);
	FGameplayTag GetStatusTagFromAbilityTag(const FGameplayTag& AbilityTag);
	FGameplayTag GetSlotFromAbilityTag(const FGameplayTag& AbilityTag);

	/* ==================== 6. 槽位管理 ====================
	 * Slot（槽位）和 InputTag（输入标签）是【同一个 FGameplayTag】，只是两个语境的叫法：
	 *   - InputTag：强调"按哪个键"（AbilityInputTagHeld 用）
	 *   - Slot    ：强调"显示在哪个格子"（装备系统用）
	 */

	// ---- 查询（纯读，不改数据）----
	// 这个技能占着【指定的】槽位吗（精确匹配，不认父子层级）
	static bool AbilityHasSlot(const FGameplayAbilitySpec& AbilitySpec, const FGameplayTag& Slot);
	// 这个技能占着【任意】槽位吗（= 已装备）
	static bool AbilityHasAnySlot(const FGameplayAbilitySpec& AbilitySpec);
	// 这个槽位被谁占着？没人占返回 nullptr
	FGameplayAbilitySpec* GetSpecWithSlot(const FGameplayTag& Slot);
	// 这个槽位空着吗
	bool SlotIsEmpty(const FGameplayTag& Slot);
	// 这个技能是被动吗（查 AbilityInfo 里配的 AbilityType，不硬编码）
	bool IsPassiveAbility(const FGameplayAbilitySpec& AbilitySpec) const;

	// ---- 修改（内部都会 MarkAbilitySpecDirty，保证复制到客户端）----
	/** 清掉这个技能占的槽位（只删它自己的 InputTag）。
	 *  bResetStatus = true ：同时把状态降回 Unlocked（【被顶掉】时用）
	 *  bResetStatus = false：状态不动（【换槽】时用，技能还是 Equipped） */
	void ClearSlot(FGameplayAbilitySpec* AbilitySpec, bool bResetStatus = true);

	/** 把技能搬到指定槽位：清旧槽 tag → 加新槽 tag → 标脏复制。不碰状态 */
	void AssignSlotToAbility(FGameplayAbilitySpec& AbilitySpec, const FGameplayTag& Slot);

	/* ==================== 7. 属性点与 SpellMenu ==================== */

	// AttributeMenu中按钮点击提示属性点
	void UpgradeAttribute(const FGameplayTag& AttributeTag);
	UFUNCTION(Server, Reliable)
	void ServerUpgradeAttribute(const FGameplayTag AttributeTag);

	// 更新SpellMenu中Ability的Status
	void UpdateAbilityStatuses(int32 Level);
	/** 按 AbilityTag 找 Spec。
	 *  注意：客户端只能找到【自己的】技能 —— ActivatableAbilities 是 COND_ReplayOrOwner，
	 *     别人（含主机）的技能列表根本不会复制给你 */
	FGameplayAbilitySpec* GetSpecFromAbilityTag(const FGameplayTag& AbilityTag);

	// SpellMenu中Spend按钮触发
	UFUNCTION(Server, Reliable)
	void ServerSpendSpellPoints(const FGameplayTag& AbilityTag);

	/* ==================== 8. 装备与被动特效 ==================== */

	/** 【Server RPC】装配入口：客户端点槽位时发来。
	 *  流程：校验状态 → 腾空目标槽（旧被动：灭特效 + EndAbility + 降级通知 UI）
	 *        → 写新槽 → Unlocked 升 Equipped → 被动则 Multicast(true) + TryActivateAbility
	 *        → ClientEquipAbility 回执 */
	UFUNCTION(Server, Reliable)
	void ServerEquipAbility(const FGameplayTag& AbilityTag, const FGameplayTag& Slot);

	/* 装备完成回执（服务器 → 触发操作的客户端）
	 * 为什么要额外发这条 RPC，而不是只靠属性复制：
	 *   ① PreviousSlot 拿不到：复制只给"最终状态"，不给"变化过程"。
	 *      UI 需要清掉旧槽位的技能球，必须知道旧槽是哪个；靠复制得自己缓存+算 diff。
	 *   ② 时序：RPC 当帧/下一帧就到；属性复制要等 NetUpdateFrequency 周期（几十~上百 ms），UI 会顿一下。
	 *   ③ 广播量：这条 RPC 让 UI 只广播 2 条（旧槽清空 + 新槽装备）；靠复制只能全量重播。
	 * 注意：但 ServerEquipAbility 是省不掉的（客户端无 Authority）；能省的只有这条 Client RPC，
	 *    且仅在"纯单机 / 你是 Listen Server Host"时可省。
	 */
	UFUNCTION(Client, Reliable)
	void ClientEquipAbility(const FGameplayTag& AbilityTag, const FGameplayTag& Status, const FGameplayTag& Slot, const FGameplayTag& PreSlot);

	/** 【Client RPC】完美闪避：服务器判定后只通知拥有者，让客户端用自己本地的
	 *  DodgeStartLocation 播 Cue（服务器不再广播给所有人） */
	UFUNCTION(Client, Reliable)
	void Client_NotifyPerfectDodge();

	/** 【Client RPC】完美格挡：服务器判定后只通知拥有者，让客户端用本地位置播 Cue（服务器不再广播给所有人） */
	UFUNCTION(Client, Reliable)
	void Client_NotifyPerfectBlock(AActor* Attacker);

	/** 【NetMulticast, Unreliable】被动特效开关。服务器调用。
	 *  ① 广播 OnActivatePassiveAbility → 在场客户端立刻亮 / 灭
	 *  ② 服务器顺手把状态写进 Character 的 ActivePassiveTags（复制属性）
	 *  注意：会丢、没有回放，所以 ② 才是权威状态；① 只是"在场者加速" */
	UFUNCTION(NetMulticast, Unreliable)
	void MulticastActivatePassiveEffect(const FGameplayTag& AbilityTags, bool bActivate);

	// 【针对槽位】清掉占着这个槽的所有技能（遍历所有技能，内部转调 ClearSlot）
	void ClearAbilitiesOfSlot(const FGameplayTag& Slot);

	bool GetDescriptionByAbilityTag(const FGameplayTag& AbilityTag, const FGameplayTag& StatusTag, int32 AbilityLevel, UMy_AbilityInfo* AbilityInfo, FString& OutDescription, FString& OutNextLevelDescription);

protected:
	/* ==================== 9. 复制 / RPC 回调 ==================== */

	/** 客户端：技能列表复制到达。首次进来时置 bStartupAbilityGiven 并广播 OnAbilityGiven */
	virtual void OnRep_ActivateAbilities() override;
	/*
	 * OnGameplayEffectAppliedDelegateToSelf 委托是只在服务器调用回调函数
	 * 因此客户端不调用这个回调函数,采用RPC解决
	 * RPC:服务器调用客户端函数，客户端执行函数
	 */
	UFUNCTION(Client, Reliable)
	void ClientEffectApplied(UAbilitySystemComponent* AbilitySystemComponent, const FGameplayEffectSpec& EffectSpec, FActiveGameplayEffectHandle ActiveGameplayEffectHandle);

	/** 【Client RPC】只通知操作者：某个技能的 Status 变了。
	 *  两个用途：① 升级解锁 / 花点升级后刷新技能球
	 *           ② 被顶掉槽位的技能降级后，让 UI 知道它变回 Unlocked */
	UFUNCTION(Client, Reliable)
	void ClientUpdateAbilityStatus(const FGameplayTag& AbilityTags, const FGameplayTag& StatusTag, int32 AbilityLevel);

	/* 输入缓冲：按下瞬间放不出来时记一次，Tick 里每帧重试。
	 * 只有本地玩家（按下发生的那个进程）会有值，服务器上别人的 ASC 永远为空 */
	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	
	/** 缓冲中的输入 Tag 和过期时间（世界时间秒） */
	FGameplayTag BufferedInputTag;
	double BufferedInputExpireTime = 0.0;
};
