// Copyright ABiao


#include "Aura/Public/My_AbilitySystem/Passive/My_PassiveNiagaraComponent.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "My_AuraGamePlayTags_Singleton.h"
#include "My_Interraction/My_CombatInterface.h"

#include "Aura/Public/My_AbilitySystem/My_AuraAbilitySystemComponent.h"
#include "Aura/Public/My_Character/MyCharacter_Base.h"

UMy_PassiveNiagaraComponent::UMy_PassiveNiagaraComponent()
{
	bAutoActivate = false;
}

void UMy_PassiveNiagaraComponent::BeginPlay()
{
	Super::BeginPlay();

	IMy_CombatInterface* CombatInterface = Cast<IMy_CombatInterface>(GetOwner());
	UMy_AuraAbilitySystemComponent* AuraASC = Cast<UMy_AuraAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwner()));

	if (AuraASC)
	{
		// 服务器：Possess 时 ASC 已接好线
		BindToASC(AuraASC);
	}
	else if (CombatInterface)
	{
		// 客户端：ASC 要等 OnRep_PlayerState 才接线，先挂着等通知
		CombatInterface->GetOnASCRegistered().AddWeakLambda(this, [this](UAbilitySystemComponent* InASC)
		{
			if (UMy_AuraAbilitySystemComponent* InAuraASC = Cast<UMy_AuraAbilitySystemComponent>(InASC))
			{
				BindToASC(InAuraASC);
			}
		});
	}
}

void UMy_PassiveNiagaraComponent::BindToASC(UMy_AuraAbilitySystemComponent* AuraASC)
{
	CachedASC = AuraASC;

	// 所有人：Multicast 到达时亮 / 灭（装配、卸下的实时通路）
	AuraASC->OnActivatePassiveAbility.AddUObject(this, &UMy_PassiveNiagaraComponent::OnPassiveActivate);

	/* 只有服务器需要"按技能列表对账"：
	 * 客户端的 ActivatableAbilities 是 COND_ReplayOrOwner，读别人永远是空，
	 * 它只靠 Multicast 事件 + ActivePassiveTags 复制 */
	if (GetOwner() == nullptr || !GetOwner()->HasAuthority()) return;

	AuraASC->OnAbilityGiven.AddUObject(this, &UMy_PassiveNiagaraComponent::OnAbilitiesGiven);
	/* check-then-subscribe：广播可能早于订阅（先查一次补救），
	 * 也可能晚于订阅（查的时候没给完，靠上面的订阅补） */
	ActivateIfEquipped(AuraASC);
}

void UMy_PassiveNiagaraComponent::OnAbilitiesGiven()
{
	ActivateIfEquipped(CachedASC.Get());
}

/* 服务器专用。
 * ASC 的 ActivatableAbilities 是 COND_ReplayOrOwner —— 客户端看不到别人的技能列表，
 * 所以在客户端查状态永远是空。客户端一律靠 Character 上复制的 ActivePassiveTags。 */
void UMy_PassiveNiagaraComponent::ActivateIfEquipped(UMy_AuraAbilitySystemComponent* AuraASC)
{
	if (AuraASC == nullptr) return;
	// 组件没有 HasAuthority()，权限问 Owner
	if (GetOwner() == nullptr || !GetOwner()->HasAuthority()) return;
	if (!AuraASC->bStartupAbilityGiven) return;

	const bool bEquipped = AuraASC->GetStatusTagFromAbilityTag(PassiveSpellTag)
	                              .MatchesTagExact(FMy_AuraGameplayTags::GetInstance().My_Abilities_Status_Equipped);

	SetVisualActive(bEquipped);

	// 写进复制容器，晚加入的客户端靠它重建
	if (AMyCharacter_Base* Char = Cast<AMyCharacter_Base>(GetOwner()))
	{
		Char->SetPassiveTagActive(PassiveSpellTag, bEquipped);
	}
}


void UMy_PassiveNiagaraComponent::OnPassiveActivate(const FGameplayTag& AbilityTags, bool bActivate)
{
	if (AbilityTags.MatchesTagExact(PassiveSpellTag))
	{
		SetVisualActive(bActivate);
	}
}

/* 客户端本地播放 / 停止。也用于服务器本地直接生效 */
void UMy_PassiveNiagaraComponent::SetVisualActive(bool bInActive)
{
	if (bInActive)
	{
		if (!IsActive()) Activate();
	}
	else if (IsActive())
	{
		Deactivate();
	}
}
