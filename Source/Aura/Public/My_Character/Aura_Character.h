// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "NiagaraComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "My_Character/MyCharacter_Base.h"
#include "My_Interraction/My_PlayerInterface.h"
#include "Aura_Character.generated.h"

class UMy_LoadScreenSaveGame;

/**
 * 
 */
UCLASS()
class AURA_API AAura_Character : public AMyCharacter_Base, public IMy_PlayerInterface
{
	GENERATED_BODY()

public:
	AAura_Character();
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;

	/** Player interface **/
	virtual int32 FindLevelForXP_Implementation(int32 InXP) override;
	virtual int32 GetXP_Implementation() const override;
	virtual int32 GetAttributePointReward_Implementation(int32 level) const override;
	virtual int32 GetAttributePointFormPlayerState_Implementation() const override;
	virtual int32 GetSpellPointReward_Implementation(int32 level) const override;
	virtual int32 GetSpellPointFormPlayerState_Implementation() const override;
	virtual void AddToXP_Implementation(int32 InXp) override;
	virtual void AddToPlayerLevel_Implementation(int32 InPlayerLevel) override;
	virtual	void AddToAttributePoint_Implementation(int32 InAttributePoint) override;
	virtual	void AddToSpellPoint_Implementation(int32 InSpellPoint) override;
	virtual void LevelUp_Implementation() override;
	virtual void ShowMagicCircle_Implementation(UMaterialInterface* DecalMaterial) override;
	virtual void HideMagicCircle_Implementation() override;
	virtual void SaveProgress_Implementation(const FName& CheckpointTag) override;
	/** end Player interface **/

	/** Combat interface **/
	virtual int32 GetPlayerLevel_Implementation() override;
	/** end Combat interface **/

	// 客户端靠复制的 bIsStunned / bIsBurned 触发：本地挂输入屏蔽 Tag、开关 Debuff 特效
	virtual void OnRep_Stunned() override;
	virtual void OnRep_Burned() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UNiagaraComponent> LevelUpNiagaraComponent;

protected:
	/* 读档：新游戏套曲线表，读档恢复等级 / 四维属性 / 经验 / 点数。
	 * 只在服务器 PossessedBy 里调一次，客户端靠属性复制 */
	void LoadProgress();

	/* 取当前存档。存档只属于主机玩家，客户端玩家 / 没有 GameMode 时返回 nullptr */
	const UMy_LoadScreenSaveGame* GetInGameSaveData();

	/* 技能：新游戏 / 客户端玩家给开局那批；读档按存档重建。
	 * ⚠️ 两条路二选一 —— GAS 不去重，同时走会让同一批技能给两次 */
	void RestoreAbilities();

	/* 把存档里的四维塞进 Spec 再应用（SetByCaller，曲线表给不了任意值） */
	void ApplyPrimaryAttributesFromSave(const UMy_LoadScreenSaveGame* SaveData) const;

	/* 防重复套 GE：PossessedBy 可能被再触发一次（重新 Possess / 复用 Pawn），
	 * GE 的 Add 不幂等，套两次主属性翻倍 */
	bool bDefaultAttributesApplied = false;

	/* 同上，防重复 GiveAbility */
	bool bAbilitiesRestored = false;

private:

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCameraComponent> TopDownCameraComponent;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USpringArmComponent> SpringArmComponent;
	
	//初始化HUD和相关ASC委托的绑定
	virtual void My_InitAbilityActorInfo() override;

	//MultRPC方便所有客户端看见其他客户端的特效
	UFUNCTION(NetMulticast, reliable)
	void MulticastLevelUpNiagaraFun() const;
};
