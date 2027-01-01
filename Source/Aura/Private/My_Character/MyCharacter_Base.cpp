// Copyright ABiao


#include "My_Character/MyCharacter_Base.h"

#include "My_AuraGamePlayTags_Singleton.h"
#include "Aura/Aura.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Aura/Public/My_AbilitySystem/My_AuraAbilitySystemComponent.h"
#include "Aura/Public/My_AbilitySystem/Passive/My_PassiveNiagaraComponent.h"
#include "Aura/Public/My_AbilitySystem/My_AuraAttributeSet.h"
#include "Net/UnrealNetwork.h"



// Sets default values
AMyCharacter_Base::AMyCharacter_Base()
{
	bReplicates = true;
	bNetLoadOnClient = true;
	PrimaryActorTick.bCanEverTick = false;

	Weapon = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Weapon"));
	Weapon->SetupAttachment(GetMesh(), TEXT("WeaponHandSocket"));
	Weapon->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	GetMesh()->SetCollisionResponseToChannel(ECC_MyProjectile, ECR_Overlap);
	GetMesh()->SetGenerateOverlapEvents(true);
	GetCapsuleComponent()->SetGenerateOverlapEvents(false); //确保mesh 和 capsule只有一个用来处理OnOverlap

	BurnDebuffComponent = CreateDefaultSubobject<UMy_DebuffNiagaraComponent>(TEXT("Burn Debuff"));
	BurnDebuffComponent->SetupAttachment(GetRootComponent());
	BurnDebuffComponent->DebuffTag = FMy_AuraGameplayTags::GetInstance().My_Debuff_Burn;

	StunDebuffComponent = CreateDefaultSubobject<UMy_DebuffNiagaraComponent>(TEXT("Stun Debuff"));
	StunDebuffComponent->SetupAttachment(GetRootComponent());
	StunDebuffComponent->DebuffTag = FMy_AuraGameplayTags::GetInstance().My_Debuff_Stun;

	EffectAttachComponent = CreateDefaultSubobject<USceneComponent>(TEXT("EffectAttachPoint"));
	EffectAttachComponent->SetupAttachment(GetRootComponent());

	HaloOfProtectionPassiveComponent = CreateDefaultSubobject<UMy_PassiveNiagaraComponent>(TEXT("HaloProtectionPassiveComponent"));
	HaloOfProtectionPassiveComponent->SetupAttachment(EffectAttachComponent);

	LifeSiphonPassiveComponent = CreateDefaultSubobject<UMy_PassiveNiagaraComponent>(TEXT("LifeSiphonPassiveComponent"));
	LifeSiphonPassiveComponent->SetupAttachment(EffectAttachComponent);

	ManaSiphonPassiveComponent =CreateDefaultSubobject<UMy_PassiveNiagaraComponent>(TEXT("ManaSiphonPassiveComponent"));
	ManaSiphonPassiveComponent->SetupAttachment(EffectAttachComponent); 
}


UAbilitySystemComponent* AMyCharacter_Base::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

UAttributeSet* AMyCharacter_Base::GetAttributeSet() const
{
	return AttributeSet;
}

UAnimMontage* AMyCharacter_Base::GetHitReactMontage_Implementation()
{
	return HitReactMontage;
}

bool AMyCharacter_Base::IsDead_Implementation() const
{
	return bDead;
}

AActor* AMyCharacter_Base::GetAvatar_Implementation()
{
	return this;
}

TArray<FMy_TaggedMontage> AMyCharacter_Base::GetAttackMontage_Implementation()
{
	return AttackMontage;
}

UNiagaraSystem* AMyCharacter_Base::GetBloodEffect_Implementation()
{
	return MeleeBloodEffect;
}

FMy_TaggedMontage AMyCharacter_Base::GetTaggedMontageByTag_Implementation(const FGameplayTag& MontageTag)
{
	for (FMy_TaggedMontage TaggedMontage : AttackMontage)
	{
		if (TaggedMontage.MontageTag == MontageTag)
		{
			return TaggedMontage;
		}
	}
	return FMy_TaggedMontage();
}

float AMyCharacter_Base::GetMeleeHitRadius_Implementation() const
{
	return MeleeHitRadius;
}

float AMyCharacter_Base::GetMeleePerfectDodgeRadius_Implementation() const
{
	return MeleePerfectDodgeRadius;
}

int32 AMyCharacter_Base::GetMinionCount_Implementation()
{
	return MinionCount;
}

void AMyCharacter_Base::IncreaseMinionCount_Implementation(int32 num)
{
	MinionCount += num;
}

EMy_CharacterClass AMyCharacter_Base::GetCharacterClass_Implementation()
{
	return CharacterClass;
}

FMy_ASCRegisteredSignature& AMyCharacter_Base::GetOnASCRegistered()
{
	return OnASCRegistered;
}

FMy_DeathSignature& AMyCharacter_Base::GetOnDeath()
{
	return OnDeath;
}

FMy_OnDamageSignature& AMyCharacter_Base::GetOnDamageSignature()
{
	return OnDamageDelegate;
}

float AMyCharacter_Base::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
                                    AController* EventInstigator, AActor* DamageCauser)
{
	// Super 内部会调 InternalTakeRadialDamage 算完距离衰减，返回值就是实际伤害
	const float DamageTaken = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	// 喊一声，让 ExecCalc 里绑的 lambda 能截获这个值
	OnDamageDelegate.Broadcast(DamageTaken);
	return DamageTaken;
}

USkeletalMeshComponent* AMyCharacter_Base::GetWeapon_Implementation()
{
	return Weapon;
}


void AMyCharacter_Base::Die(const FVector& DeathImpulse)
{
	// Boss 的武器合在角色网格里（Weapon 组件没网格）→ 没武器网格就不 detach
	if (Weapon != nullptr && Weapon->GetSkinnedAsset() != nullptr)
	{
		Weapon->DetachFromComponent(FDetachmentTransformRules(EDetachmentRule::KeepWorld, true));
	}
	MulticastHandleDeath(DeathImpulse);
}

void AMyCharacter_Base::MulticastHandleDeath_Implementation(const FVector& DeathImpulse)
{
	UGameplayStatics::PlaySoundAtLocation(this, DeathSound, GetActorLocation());

	// 布娃娃 + 死亡冲量。bVelChange 必须为 false：true 会把 DeathImpulse（默认 14000）当成速度变化
	// → 140 m/s，所有敌人（尤其 Boss 大网格）都会被打飞；false 按质量算冲量，小怪飞一点、Boss 只倒一下
	if (Weapon != nullptr && Weapon->GetSkinnedAsset() != nullptr)
	{
		Weapon->SetSimulatePhysics(true);
		Weapon->SetEnableGravity(true);
		Weapon->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
		Weapon->AddImpulse(DeathImpulse * 0.04f, NAME_None, false); // ★ 武器冲量（0.04 倍，因为轻）
	}

	GetMesh()->SetSimulatePhysics(true);
	GetMesh()->SetEnableGravity(true);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	GetMesh()->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	GetMesh()->AddImpulse(DeathImpulse, NAME_None, false); // ★ 身体冲量（全量，按质量）

	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Dissolve();

	bDead = true;
	OnDeath.Broadcast(this);

	// 死亡状态标签（NetMulticast：服务器和客户端各挂各的 Loose Tag），闪避等能力的 ActivationBlockedTags 读它
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->AddLooseGameplayTag(FMy_AuraGameplayTags::GetInstance().My_State_Dead);
	}
}

void AMyCharacter_Base::Dissolve()
{
	if (IsValid(DissolveMaterialInstance))
	{
		UMaterialInstanceDynamic* DynamicMaterial = UMaterialInstanceDynamic::Create(DissolveMaterialInstance, this);
		// 所有材质槽共用同一个 MID：多材质槽模型（Boss/Grux）也能整体消融，Timeline 只需驱动一个实例
		const int32 NumMaterials = GetMesh()->GetNumMaterials();
		for (int32 i = 0; i < NumMaterials; ++i)
		{
			GetMesh()->SetMaterial(i, DynamicMaterial);
		}
		StartDissolveTimeline(DynamicMaterial);
	}

	if (IsValid(WeaponDissolveMaterialInstance) && Weapon != nullptr && Weapon->GetSkinnedAsset() != nullptr)
	{
		UMaterialInstanceDynamic* DynamicMaterial = UMaterialInstanceDynamic::Create(WeaponDissolveMaterialInstance, this);
		Weapon->SetMaterial(0, DynamicMaterial);
		StartWeaponDissolveTimeline(DynamicMaterial);
	}
}


// Called when the game starts or when spawned
void AMyCharacter_Base::BeginPlay()
{
	Super::BeginPlay();
}

void AMyCharacter_Base::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AMyCharacter_Base, bIsStunned);
	DOREPLIFETIME(AMyCharacter_Base, bIsBurned);
	DOREPLIFETIME(AMyCharacter_Base, ActivePassiveTags);
}

void AMyCharacter_Base::SetPassiveTagActive(const FGameplayTag& PassiveTag, bool bActive)
{
	if (!HasAuthority() || !PassiveTag.IsValid()) return;

	if (bActive)
	{
		ActivePassiveTags.AddTag(PassiveTag);
	}
	else
	{
		ActivePassiveTags.RemoveTag(PassiveTag);
	}
}

/* 客户端：容器一到就按它重建 / 熄灭身上所有被动特效。
 * 初始复制也会触发，所以晚加入的客户端也能一次对齐 */
void AMyCharacter_Base::OnRep_ActivePassiveTags()
{
	TArray<UMy_PassiveNiagaraComponent*> PassiveComps;
	GetComponents<UMy_PassiveNiagaraComponent>(PassiveComps);

	for (UMy_PassiveNiagaraComponent* Comp : PassiveComps)
	{
		if (Comp == nullptr || !Comp->PassiveSpellTag.IsValid()) continue;
		Comp->SetVisualActive(ActivePassiveTags.HasTagExact(Comp->PassiveSpellTag));
	}
}

void AMyCharacter_Base::StunTagChanged(const FGameplayTag CallBackTag, int32 NewCount)
{
	bIsStunned = NewCount > 0;
	GetCharacterMovement()->MaxWalkSpeed = bIsStunned ? 0.f : BaseWalkSpeed;
}

void AMyCharacter_Base::BurnTagChanged(const FGameplayTag CallBackTag, int32 NewCount)
{
	bIsBurned = NewCount > 0;
}

void AMyCharacter_Base::OnRep_Stunned()
{
}

void AMyCharacter_Base::OnRep_Burned()
{
}

FVector AMyCharacter_Base::GetWeaponSockLocation_Implementation(const FGameplayTag& SocketTag)
{
	const FMy_AuraGameplayTags& GameplayTags = FMy_AuraGameplayTags::GetInstance();
	if (SocketTag.MatchesTagExact(GameplayTags.My_CombatSocket_Weapon) && IsValid(Weapon))
	{
		return Weapon->GetSocketLocation(WeaponTipSockName);
	}
	if (SocketTag.MatchesTagExact(GameplayTags.My_CombatSocket_LeftHand))
	{
		return GetMesh()->GetSocketLocation(LeftHandSockName);
	}
	if (SocketTag.MatchesTagExact(GameplayTags.My_CombatSocket_RightHand))
	{
		return GetMesh()->GetSocketLocation(RightHandSockName);
	}
	if (SocketTag.MatchesTagExact(GameplayTags.My_CombatSocket_Tail))
	{
		return GetMesh()->GetSocketLocation(TailSockName);
	}
	return FVector();
}


void AMyCharacter_Base::My_InitAbilityActorInfo()
{
}


void AMyCharacter_Base::ApplyEffectToSelf(TSubclassOf<UGameplayEffect> GamePlayEffect, float Level) const
{
	if (GetAbilitySystemComponent() && GamePlayEffect)
	{
		FGameplayEffectContextHandle ContextHandle = GetAbilitySystemComponent()->MakeEffectContext();
		ContextHandle.AddSourceObject(this);

		FGameplayEffectSpecHandle EffectSpecHandle = GetAbilitySystemComponent()->MakeOutgoingSpec(GamePlayEffect, Level, ContextHandle);

		GetAbilitySystemComponent()->ApplyGameplayEffectSpecToTarget(*EffectSpecHandle.Data.Get(), GetAbilitySystemComponent());
	}
}

void AMyCharacter_Base::InitializeDefaultAttribute() const
{
	ApplyEffectToSelf(DefaultPrimaryAttributeEffectClass, 1.0f);
	ApplyEffectToSelf(DefaultSecondAttributeEffectClass, 1.0f);
	ApplyEffectToSelf(InitVitalAttributeEffectClass, 1.0f);
}

void AMyCharacter_Base::RefreshSecondaryAttributes(bool bTopOff)
{
	if (!HasAuthority() || !AbilitySystemComponent || !DefaultSecondAttributeEffectClass) return;

	UMy_AuraAttributeSet* MyAS = Cast<UMy_AuraAttributeSet>(AttributeSet);
	if (!MyAS) return;

	//先记下当前值：移除 GE 的瞬间 MaxHealth/MaxMana 会掉回基础值，
	//而 PreAttributeChange 里对 Max 变化的钳制会把当前 Health/Mana 一起压下去
	const float PrevHealth = MyAS->GetHealth();
	const float PrevMana = MyAS->GetMana();

	//必须先移除旧的那一份：Secondary GE 的 modifier 是 Add，
	//直接重复应用会叠加成双倍 Max
	AbilitySystemComponent->RemoveActiveGameplayEffectBySourceEffect(
		DefaultSecondAttributeEffectClass, AbilitySystemComponent, -1);

	//重新应用，MMC 会在 ApplyGameplayEffectSpec 里按当前的 Level / Vigor / Intelligence 重新求值
	ApplyEffectToSelf(DefaultSecondAttributeEffectClass, 1.0f);

	//恢复当前值：升级补满到新 Max，加点则保持刷新前的量（只涨上限）
	MyAS->SetHealth(bTopOff ? MyAS->GetMaxHealth() : FMath::Min(PrevHealth, MyAS->GetMaxHealth()));
	MyAS->SetMana(bTopOff ? MyAS->GetMaxMana() : FMath::Min(PrevMana, MyAS->GetMaxMana()));
}

void AMyCharacter_Base::AddCharacterAbilities()
{
	// Ability添加到服务器,replicate到客户端
	if (!HasAuthority()) return;

	UMy_AuraAbilitySystemComponent* ASC = CastChecked<UMy_AuraAbilitySystemComponent>(AbilitySystemComponent);

	ASC->AddCharacterAbilitiesFromASC(StartupAbility);
	ASC->AddCharacterPassiveAbilitiesFromASC(StartupPassiveAbility);

	/* 主动 + 被动都给完了才算"技能列表就绪"，必须放在两个发放调用之后。
	 * 消费者：① Overlay 技能图标重建 ② 服务器侧被动对账（ActivateIfEquipped）
	 * ⚠️ 客户端不靠这个 —— 它读不到别人的技能列表，被动特效走 ActivePassiveTags 复制 */
	ASC->bStartupAbilityGiven = true;
	ASC->OnAbilityGiven.Broadcast();
}
