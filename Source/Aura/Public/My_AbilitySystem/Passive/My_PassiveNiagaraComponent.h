// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "NiagaraComponent.h"
#include "My_PassiveNiagaraComponent.generated.h"

class UMy_AuraAbilitySystemComponent;

/**
 * 
 */
UCLASS()
class AURA_API UMy_PassiveNiagaraComponent : public UNiagaraComponent
{
	GENERATED_BODY()
public:
	UMy_PassiveNiagaraComponent();

	/** 这个组件对应哪个被动技能（如 My_Abilities.Passive.HaloOfProtection），蓝图里配。
	 *  所有匹配都靠它：Multicast 的 AbilityTag、ActivePassiveTags 里的 Tag */
	UPROPERTY(EditDefaultsOnly)
	FGameplayTag PassiveSpellTag;

	/** 客户端本地播放 / 停止。不做权限判断，也不查技能状态。
	 *  调用者：OnRep_ActivePassiveTags（客户端）、OnPassiveActivate、ActivateIfEquipped（服务器） */
	void SetVisualActive(bool bInActive);

protected:
	virtual void BeginPlay() override;

	/** ASC 就绪后的统一绑定入口。两边绑的东西不一样：
	 *  客户端：只绑 OnActivatePassiveAbility（靠 Multicast 事件）
	 *  服务器：额外绑 OnAbilityGiven + 立刻查一次（按技能列表对账） */
	void BindToASC(UMy_AuraAbilitySystemComponent* AuraASC);

	/** MulticastActivatePassiveEffect 到达后的回调：Tag 匹配就亮 / 灭 */
	void OnPassiveActivate(const FGameplayTag& AbilityTags, bool bActivate);

	/** 【仅服务器】按技能列表对账：状态是 Equipped 就点亮，并写进 Character 的 ActivePassiveTags。
	 *  客户端不跑 —— ActivatableAbilities 是 COND_ReplayOrOwner，查别人的永远是空 */
	void ActivateIfEquipped(UMy_AuraAbilitySystemComponent* AuraASC);

	/** 服务器技能列表就绪（OnAbilityGiven）时的入口，转调 ActivateIfEquipped */
	void OnAbilitiesGiven();

	/** 缓存的 ASC，定时器 / 委托回调里用，避免每次重新 Cast */
	TWeakObjectPtr<UMy_AuraAbilitySystemComponent> CachedASC;
};
