// Copyright ABiao

#include "My_Controler/My_AuraPlayerState.h"
#include "Aura/Public/My_AbilitySystem/My_AuraAbilitySystemComponent.h"
#include "Aura/Public/My_AbilitySystem/My_AuraAttributeSet.h"
#include "GameFramework/PlayerController.h"
#include "Net/UnrealNetwork.h"

AMy_AuraPlayerState::AMy_AuraPlayerState()
{
	NetUpdateFrequency = 100.0f;

	//GAS
	AbilitySystemComponent = CreateDefaultSubobject<UMy_AuraAbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	AttributeSet = CreateDefaultSubobject<UMy_AuraAttributeSet>("AttributeSet");
}

void AMy_AuraPlayerState::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AMy_AuraPlayerState, Level);
	DOREPLIFETIME(AMy_AuraPlayerState, XP);
	DOREPLIFETIME(AMy_AuraPlayerState, AttributePoint);
	DOREPLIFETIME(AMy_AuraPlayerState, SpellPoint);
}

UAbilitySystemComponent* AMy_AuraPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

UAttributeSet* AMy_AuraPlayerState::GetAttributeSet() const
{
	return AttributeSet;
}

void AMy_AuraPlayerState::OnRep_Level(int32 OldLevel)
{
	OnLevelChanged.Broadcast(Level);
}

void AMy_AuraPlayerState::OnRep_XP(int32 OldXP)
{
	OnXPChanged.Broadcast(XP);
}

void AMy_AuraPlayerState::OnRep_AttributePoint(int32 OldAttributePoint)
{
	OnAttributePointChanged.Broadcast(AttributePoint);
}

void AMy_AuraPlayerState::OnRep_SpellPoint(int32 OldSpellPoint)
{
	OnSpellPointChanged.Broadcast(SpellPoint);
}

void AMy_AuraPlayerState::SetXP(int32 number)
{
	XP = number;
	OnXPChanged.Broadcast(XP);
}

void AMy_AuraPlayerState::SetLevel(int32 number)
{
	Level = number;
	OnLevelChanged.Broadcast(Level);
}


void AMy_AuraPlayerState::SetAttributePoint(int32 number)
{
	AttributePoint = number;
	OnAttributePointChanged.Broadcast(AttributePoint);
}

void AMy_AuraPlayerState::SetSpellPoint(int32 number)
{
	SpellPoint = number;
	OnSpellPointChanged.Broadcast(SpellPoint);
}

void AMy_AuraPlayerState::AddXP(int32 number)
{
	XP += number;
	OnXPChanged.Broadcast(XP);
}

void AMy_AuraPlayerState::AddToLevel(int32 number)
{
	Level += number;
	OnLevelChanged.Broadcast(Level);

	//只有这里算「真的升级」：读档走 SetLevel，不会走到这
	OnLevelUp.Broadcast(Level);

	/* 委托是本地的，跨不了机器。远程客户端要靠 RPC 才能收到通知。
	 * 主机玩家的 PC 是 local，上面已经广播过了，不用重复发 */
	if (const APlayerController* PC = Cast<APlayerController>(GetOwner()))
	{
		if (!PC->IsLocalController())
		{
			ClientNotifyLevelUp(Level);
		}
	}
}

void AMy_AuraPlayerState::ClientNotifyLevelUp_Implementation(int32 NewLevel)
{
	OnLevelUp.Broadcast(NewLevel);
}
void AMy_AuraPlayerState::AddAttributePoint(int32 number)
{
	AttributePoint += number;
	OnAttributePointChanged.Broadcast(AttributePoint);
}

void AMy_AuraPlayerState::AddSpellPoint(int32 number)
{
	SpellPoint += number;
	OnSpellPointChanged.Broadcast(SpellPoint);
}

