// Copyright ABiao


#include "My_Character/Aura_Character.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Aura/Public/My_AbilitySystem/My_AuraAbilitySystemComponent.h"
#include "Aura/Public/My_AbilitySystem/My_AuraAttributeSet.h"
#include "My_AuraGamePlayTags_Singleton.h"
#include "Aura/Public/My_AbilitySystem/Data/My_LevelUpInfo.h"
#include "My_Controler/My_AuraPlayerState.h"
#include "My_Controler/My_Aura_Controller.h"
#include "My_GameMode/MyGameModeBase.h"
#include "My_GameMode/My_LoadScreenSaveGame.h"
#include "My_UI/HUD/My_AuraHUD.h"
#include "Kismet/GameplayStatics.h"


AAura_Character::AAura_Character()
{
	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	SpringArmComponent->SetupAttachment(GetRootComponent());
	SpringArmComponent->SetRelativeRotation(FRotator(-45.f, 0.f, 0.f)); // 俯 45° 斜向下
	SpringArmComponent->TargetArmLength = 800.f; // 弹簧臂长度
	SpringArmComponent->SetUsingAbsoluteRotation(true); // 相机上下视角独立，不跟随角色俯仰
	SpringArmComponent->bDoCollisionTest = false; // 关闭相机撞墙自动拉近功能，相机固定距离穿墙

	TopDownCameraComponent = CreateDefaultSubobject<UCameraComponent>(FName("TopDownCamera"));
	TopDownCameraComponent->SetupAttachment(SpringArmComponent, USpringArmComponent::SocketName);
	TopDownCameraComponent->bUsePawnControlRotation = false; // 鼠标输入不驱动相机旋转，相机固定俯视，只转角色

	LevelUpNiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>("LevelUpNiagaraComponent");
	LevelUpNiagaraComponent->SetupAttachment(GetRootComponent());
	LevelUpNiagaraComponent->bAutoActivate = false;

	// 角色在移动时自动朝向移动方向
	GetCharacterMovement()->bOrientRotationToMovement = true;
	// Yaw 左右转向
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f); // 每秒旋转 540 度
	// 禁用平面约束（测试时可以先禁用）
	GetCharacterMovement()->bConstrainToPlane = false;
	GetCharacterMovement()->bSnapToPlaneAtStart = false;

	// 第三人称游戏设置
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	CharacterClass = EMy_CharacterClass::Elementalist;
}

void AAura_Character::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	/* 服务器专属：客户端调用 Possess 会被引擎直接拒绝，不会进到这里 */

	// ① 接线：把 ASC 的 Owner / Avatar 绑上，之后套 GE 才找得到 AttributeSet
	My_InitAbilityActorInfo();

	// ② 数据：等级 / 属性 / 经验 / 点数（内部区分新游戏和读档）
	LoadProgress();

	// ③ 技能：开局那批 / 存档那批，二选一（读档恢复走 RestoreAbilities 内部判断）
	RestoreAbilities();

	// ④ 世界：Checkpoint 点亮 / 刷怪点是否已刷
	//   GameMode 内部有幂等 guard，服务器上多个玩家 Possess 也只跑一次
	if (AMyGameModeBase* MyGameMode = Cast<AMyGameModeBase>(UGameplayStatics::GetGameMode(this)))
	{
		MyGameMode->LoadWorldState(GetWorld());
	}
}

void AAura_Character::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

	/* 客户端唯一入口：只接线，不碰属性数据。
	 * 属性值由服务器复制过来（AttributeSet 里每个属性都标了 ReplicatedUsing） */
	My_InitAbilityActorInfo();
}

void AAura_Character::Die(const FVector& DeathImpulse)
{
	Super::Die(DeathImpulse);

	/* Die 只在服务器跑（HandleIncomingDamage 只处理服务器变化的 IncomingDamage）。
	 * 这里再判一次是兜底：客户端本地调用不该触发重生调度 */
	if (!HasAuthority()) return;

	/* 角色只上报「我死了」，重生和死亡提示都归规则层（GameMode）编排 */
	if (AMyGameModeBase* MyGameMode = Cast<AMyGameModeBase>(UGameplayStatics::GetGameMode(this)))
	{
		MyGameMode->ScheduleRespawn(this);
	}
}

void AAura_Character::My_InitAbilityActorInfo()
{
	/* 只做「接线」：把 ASC 和 PlayerState / Character 绑好，然后广播。
	 * 属性、等级这些「数据」不在这里初始化 —— 那是 LoadProgress 的活。
	 * 服务器和客户端都会调这个函数，所以每一步都必须是幂等的 */

	//1.Init ability actor info for sever
	/* 服务器 UnPossess 会把 Pawn 的 PlayerState 置空，而 PlayerState 是带 RepNotify 的复制属性，
	 * 这个空值会复制到客户端并触发 OnRep_PlayerState —— 重生断开旧 Pawn 的那一刻客户端就会收到 nullptr。
	 * 此时角色正在被销毁，没有可接线的对象，直接返回 */
	AMy_AuraPlayerState* AuraPlayerState = GetPlayerState<AMy_AuraPlayerState>();
	if (AuraPlayerState == nullptr) return;
	AuraPlayerState->GetAbilitySystemComponent()->InitAbilityActorInfo(AuraPlayerState, this);

	//2.当AbilityActorInfo设置后,就使用AbilityActorinfoSet(),进行代码耦合
	//处理捡东西的GE
	Cast<UMy_AuraAbilitySystemComponent>(AuraPlayerState->GetAbilitySystemComponent())->AbilityActorInfoSet();

	//把PlayerState中的AbilitySystemComponent组件赋值给Aura_Character,避免野指针
	AbilitySystemComponent = AuraPlayerState->GetAbilitySystemComponent();
	AttributeSet = AuraPlayerState->GetAttributeSet();

	// 重生 / 首次 Possess：清掉上一世死亡时挂的 My_State.Dead，否则闪避的 ActivationBlockedTags 会一直把它挡住
	AbilitySystemComponent->RemoveLooseGameplayTag(FMy_AuraGameplayTags::GetInstance().My_State_Dead);

	AbilitySystemComponent->RegisterGameplayTagEvent(FMy_AuraGameplayTags::GetInstance().My_Debuff_Stun, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &AAura_Character::StunTagChanged);
	AbilitySystemComponent->RegisterGameplayTagEvent(FMy_AuraGameplayTags::GetInstance().My_Debuff_Burn, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &AAura_Character::BurnTagChanged);

	//3.调用Initlayout(),在AMy_AuraHUD类中
	//因为这时候服务器和客户端的四个参数都为真
	//APlayerController* PC, APlayerState* PS, UAbilitySystemComponent* ASC, UAttributeSet* AS
	//Todo:多人游戏客服端中，只有自己的Controller，其他人的controller为空，所以不用特判，跳过即可
	if (AMy_Aura_Controller* Aura_Controller = Cast<AMy_Aura_Controller>(GetController()))
	{
		if (AMy_AuraHUD* AuraHUD = Cast<AMy_AuraHUD>(Aura_Controller->GetHUD()))
		{
			AuraHUD->InitOverlay(Aura_Controller, AuraPlayerState, AbilitySystemComponent, AttributeSet);
		}
	}

	//4.★ 广播"ASC 已就绪"
	//  谁在等它：UMy_DebuffNiagaraComponent / 被动技能特效组件 这类"通用零件"。
	//  它们的 BeginPlay 可能早于这里的初始化（客户端的 ASC 要等 OnRep_PlayerState），
	//  所以它们会先挂在 OnASCRegistered 上，等这一行广播之后再去注册 Tag 监听。
	//  ⚠️ 不广播的话，那些组件永远收不到通知 —— 不报错、不崩，只是特效永远不出现。
	OnASCRegistered.Broadcast(AbilitySystemComponent);
}


void AAura_Character::LoadProgress()
{
	/* 客户端不参与：属性 / 等级都靠复制，本地算一遍只会先闪一下默认值 */
	if (!HasAuthority()) return;

	AMy_AuraPlayerState* MyPlayerState = GetPlayerState<AMy_AuraPlayerState>();
	if (!MyPlayerState) return;

	/* 守卫挂在 PlayerState 上而不是 Pawn 上：ASC / AttributeSet 属于 PlayerState，
	 * 死亡重生只换 Pawn 不换 ASC —— 挂 Pawn 上每次重生都是新对象，等于没守卫。
	 * 重生时等级 / 属性 / 技能都还在 ASC 里，再套一遍默认 GE 主属性会翻倍 */
	if (MyPlayerState->bAttributesInitialized)
	{
		/* 但身上那张 Secondary GE 的 SourceObject 是弱引用，指着已经销毁的旧 Pawn，
		 * 不重套的话下次重算（升级 / 加点）MMC 会取到空指针。
		 * 摘掉旧的用新 Pawn 重套，血蓝顺手回满 */
		RefreshSecondaryAttributes(true);
		return;
	}
	MyPlayerState->bAttributesInitialized = true;

	/* 存档只属于主机。服务器上每个玩家的 Pawn 都会被 Possess，
	 * 不判断就会把主机的进度套给所有人。客户端玩家一律走曲线表默认值 */
	if (!IsLocallyControlled())
	{
		Super::InitializeDefaultAttribute();
		return;
	}

	const UMy_LoadScreenSaveGame* SaveData = GetInGameSaveData();
	if (!SaveData) return;

	// 新游戏：和敌人一样，按职业 + 等级套曲线表
	if (SaveData->bFirstTimeLoadIn)
	{
		Super::InitializeDefaultAttribute();
		return;
	}

	/* 读档：先恢复等级 / 经验 / 点数。
	 * 顺序不能反：次属性的 MMC 会读等级，晚了会算到旧值 */
	MyPlayerState->SetLevel(SaveData->PlayerLevel);
	MyPlayerState->SetXP(SaveData->XP);
	MyPlayerState->SetAttributePoint(SaveData->AttributePoint);
	MyPlayerState->SetSpellPoint(SaveData->SpellPoint);

	// 忘了配 SetByCaller 版主属性 GE 就退回曲线表，否则四维是 0，次属性会算成负的
	if (!LoadPrimaryAttributeEffectClass)
	{
		Super::InitializeDefaultAttribute();
		return;
	}

	// 主属性：SetByCaller 注入存档里的四维
	ApplyPrimaryAttributesFromSave(SaveData);

	// 次属性和血蓝：由主属性算出来（护甲 / 暴击 / MaxHealth / MaxMana）
	ApplyEffectToSelf(DefaultSecondAttributeEffectClass, 1.f);
	ApplyEffectToSelf(InitVitalAttributeEffectClass, 1.f);
}

void AAura_Character::ApplyPrimaryAttributesFromSave(const UMy_LoadScreenSaveGame* SaveData) const
{
	/* 四维是任意值（加点、装备、药水叠出来的），曲线表配不出来，
	 * 所以用 SetByCaller 把存档里的数塞进 Spec 再应用 */
	if (!SaveData || !AbilitySystemComponent || !LoadPrimaryAttributeEffectClass) return;

	FGameplayEffectContextHandle ContextHandle = AbilitySystemComponent->MakeEffectContext();
	ContextHandle.AddSourceObject(this);

	const FGameplayEffectSpecHandle SpecHandle =
		AbilitySystemComponent->MakeOutgoingSpec(LoadPrimaryAttributeEffectClass, 1.f, ContextHandle);
	if (!SpecHandle.IsValid()) return;

	/* Data Tag 必须和 GE 里每个 Modifier 的 SetByCaller Tag 完全一致，对不上会静默取 0 */
	const FMy_AuraGameplayTags& GameplayTags = FMy_AuraGameplayTags::GetInstance();
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.My_Attribute_Primary_Strength, SaveData->Strength);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.My_Attribute_Primary_Intelligence, SaveData->Intelligence);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.My_Attribute_Primary_Resilience, SaveData->Resilience);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.My_Attribute_Primary_VIgor, SaveData->Vigor);

	AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
}

const UMy_LoadScreenSaveGame* AAura_Character::GetInGameSaveData()
{
	/* 存档只属于主机玩家：服务器上远程玩家的 Pawn 也会走到这里，不能让他们读到主机的档 */
	if (!IsLocallyControlled()) return nullptr;

	AMyGameModeBase* MyGameMode = Cast<AMyGameModeBase>(UGameplayStatics::GetGameMode(this));
	if (!MyGameMode) return nullptr;

	return MyGameMode->RetrieveInGameSaveData();
}

void AAura_Character::RestoreAbilities()
{
	if (!HasAuthority()) return;

	/* 技能挂在 PlayerState 的 ASC 上，重生时还在 —— 再给一遍就是双份技能 */
	AMy_AuraPlayerState* MyPlayerState = GetPlayerState<AMy_AuraPlayerState>();
	if (!MyPlayerState || MyPlayerState->bAbilitiesRestored) return;
	MyPlayerState->bAbilitiesRestored = true;

	UMy_AuraAbilitySystemComponent* AuraASC = Cast<UMy_AuraAbilitySystemComponent>(AbilitySystemComponent);
	if (!AuraASC) return;

	const UMy_LoadScreenSaveGame* SaveData = GetInGameSaveData();

	/* 老存档（这个功能加之前存的）SavedAbilities 是空的 → 退回开局那批，不至于空手进游戏 */
	if (SaveData && !SaveData->bFirstTimeLoadIn && SaveData->SavedAbilities.Num() > 0)
	{
		AuraASC->AddCharacterAbilitiesFromSaveData(SaveData->SavedAbilities, StartupPassiveAbility);
	}
	else
	{
		// 新游戏 / 客户端玩家：开局主动技能 + 开局被动一起给
		AddCharacterAbilities();
	}

	/* 技能树外的常驻主动能力（闪避这类）不在 AbilityInfo 里、不进存档，
	 * 读档路径不会从 SavedAbilities 恢复，这里按类去重补发一次 */
	AuraASC->AddAlwaysGivenActives(StartupAbility);
}

void AAura_Character::SaveProgress_Implementation(const FName& CheckpointTag)
{
	/* 只有服务器能写盘：客户端写的是本地文件，重启就没了 */
	if (!HasAuthority()) return;

	/* 只有主机玩家能写存档。客户端玩家碰到存档点不该覆盖主机的进度 */
	if (!IsLocallyControlled()) return;

	AMyGameModeBase* MyGameMode = Cast<AMyGameModeBase>(UGameplayStatics::GetGameMode(this));
	if (!MyGameMode) return;

	UMy_LoadScreenSaveGame* SaveData = MyGameMode->RetrieveInGameSaveData();
	if (!SaveData) return;

	SaveData->PlayerStartTag = CheckpointTag;

	if (const AMy_AuraPlayerState* MyPlayerState = GetPlayerState<AMy_AuraPlayerState>())
	{
		SaveData->PlayerLevel = MyPlayerState->GetPlayerLevel();
		SaveData->XP = MyPlayerState->GetXP();
		SaveData->AttributePoint = MyPlayerState->GetAttributePoint();
		SaveData->SpellPoint = MyPlayerState->GetSpellPoint();
	}

	const UAttributeSet* MyAttributeSet = GetAttributeSet();
	SaveData->Strength = UMy_AuraAttributeSet::GetStrengthAttribute().GetNumericValue(MyAttributeSet);
	SaveData->Intelligence = UMy_AuraAttributeSet::GetIntelligenceAttribute().GetNumericValue(MyAttributeSet);
	SaveData->Resilience = UMy_AuraAttributeSet::GetResilienceAttribute().GetNumericValue(MyAttributeSet);
	SaveData->Vigor = UMy_AuraAttributeSet::GetVIgorAttribute().GetNumericValue(MyAttributeSet);

	/* 技能：压成 Tag 列表（AbilityTag / 槽位 / 状态 / 等级），读档时靠 AbilityInfo 换回 Class */
	if (UMy_AuraAbilitySystemComponent* AuraASC = Cast<UMy_AuraAbilitySystemComponent>(AbilitySystemComponent))
	{
		AuraASC->SaveAbilitiesTo(SaveData->SavedAbilities);
	}

	/* 存档里已经有真实属性了，下次进关卡不要再套一遍曲线表的默认值 */
	SaveData->bFirstTimeLoadIn = false;

	MyGameMode->SaveInGameProgressData(SaveData);
}

int32 AAura_Character::FindLevelForXP_Implementation(int32 InXP)
{
	AMy_AuraPlayerState* AuraPlayerState = GetPlayerState<AMy_AuraPlayerState>();
	check(AuraPlayerState);
	return AuraPlayerState->LevelUpInfo->FindLevelForXP(InXP);
}

int32 AAura_Character::GetPlayerLevel_Implementation()
{
	const AMy_AuraPlayerState* AuraPlayerState = GetPlayerState<AMy_AuraPlayerState>();
	check(AuraPlayerState);
	return AuraPlayerState->GetPlayerLevel();
}

int32 AAura_Character::GetXP_Implementation() const
{
	const AMy_AuraPlayerState* AuraPlayerState = GetPlayerState<AMy_AuraPlayerState>();
	check(AuraPlayerState);
	return AuraPlayerState->GetXP();
}

int32 AAura_Character::GetAttributePointReward_Implementation(int32 level) const
{
	const AMy_AuraPlayerState* AuraPlayerState = GetPlayerState<AMy_AuraPlayerState>();
	check(AuraPlayerState);
	return AuraPlayerState->LevelUpInfo->LevelUpInformation[level].AttributePointReward;
}

int32 AAura_Character::GetAttributePointFormPlayerState_Implementation() const
{
	const AMy_AuraPlayerState* AuraPlayerState = GetPlayerState<AMy_AuraPlayerState>();
	check(AuraPlayerState);
	return AuraPlayerState->GetAttributePoint();
}

int32 AAura_Character::GetSpellPointReward_Implementation(int32 level) const
{
	const AMy_AuraPlayerState* AuraPlayerState = GetPlayerState<AMy_AuraPlayerState>();
	check(AuraPlayerState);
	return AuraPlayerState->LevelUpInfo->LevelUpInformation[level].SpellPointReward;
}

int32 AAura_Character::GetSpellPointFormPlayerState_Implementation() const
{
	const AMy_AuraPlayerState* AuraPlayerState = GetPlayerState<AMy_AuraPlayerState>();
	check(AuraPlayerState);
	return AuraPlayerState->GetSpellPoint();
}

void AAura_Character::AddToXP_Implementation(int32 InXp)
{
	AMy_AuraPlayerState* AuraPlayerState = GetPlayerState<AMy_AuraPlayerState>();
	check(AuraPlayerState);
	AuraPlayerState->AddXP(InXp);
}

void AAura_Character::AddToPlayerLevel_Implementation(int32 InPlayerLevel)
{
	AMy_AuraPlayerState* AuraPlayerState = GetPlayerState<AMy_AuraPlayerState>();
	check(AuraPlayerState);
	AuraPlayerState->AddToLevel(InPlayerLevel);

	if (UMy_AuraAbilitySystemComponent* AuraASC = Cast<UMy_AuraAbilitySystemComponent>(GetAbilitySystemComponent()))
	{
		AuraASC->UpdateAbilityStatuses(IMy_CombatInterface::Execute_GetPlayerLevel(this));
	}
}

void AAura_Character::AddToAttributePoint_Implementation(int32 InAttributePoint)
{
	AMy_AuraPlayerState* AuraPlayerState = GetPlayerState<AMy_AuraPlayerState>();
	check(AuraPlayerState);
	AuraPlayerState->AddAttributePoint(InAttributePoint);
}


void AAura_Character::AddToSpellPoint_Implementation(int32 InSpellPoint)
{
	AMy_AuraPlayerState* AuraPlayerState = GetPlayerState<AMy_AuraPlayerState>();
	check(AuraPlayerState);
	AuraPlayerState->AddSpellPoint(InSpellPoint);
}

void AAura_Character::LevelUp_Implementation()
{
	MulticastLevelUpNiagaraFun();
}

void AAura_Character::ShowMagicCircle_Implementation(UMaterialInterface* DecalMaterial)
{
	if (AMy_Aura_Controller* AuraPC = Cast<AMy_Aura_Controller>(GetController()))
	{
		AuraPC->ShowMagicCircle(DecalMaterial);
	}
}

void AAura_Character::HideMagicCircle_Implementation()
{
	if (AMy_Aura_Controller* AuraPC = Cast<AMy_Aura_Controller>(GetController()))
	{
		AuraPC->HideMagicCircle();
	}
}


void AAura_Character::MulticastLevelUpNiagaraFun_Implementation() const
{
	if (IsValid(LevelUpNiagaraComponent))
	{
		const FVector CameraLocation = TopDownCameraComponent->GetComponentLocation();
		const FVector NiagaraLocation = LevelUpNiagaraComponent->GetComponentLocation();
		const FRotator ToCamera = (CameraLocation - NiagaraLocation).Rotation();
		LevelUpNiagaraComponent->SetWorldRotation(ToCamera);
		LevelUpNiagaraComponent->Activate(true);
	}
}


void AAura_Character::OnRep_Stunned()
{
	if (UMy_AuraAbilitySystemComponent* AuraASC = Cast<UMy_AuraAbilitySystemComponent>(AbilitySystemComponent))
	{
		const FMy_AuraGameplayTags& GameplayTags = FMy_AuraGameplayTags::GetInstance();
		FGameplayTagContainer BlockedTags;
		BlockedTags.AddTag(GameplayTags.My_Player_Block_CursorTrace);
		BlockedTags.AddTag(GameplayTags.My_Player_Block_InputHeld);
		BlockedTags.AddTag(GameplayTags.My_Player_Block_InputPressed);
		BlockedTags.AddTag(GameplayTags.My_Player_Block_InputReleased);

		if (bIsStunned)
		{
			AuraASC->AddLooseGameplayTags(BlockedTags);
			StunDebuffComponent->Activate();
		}
		else
		{
			AuraASC->RemoveLooseGameplayTags(BlockedTags);
			StunDebuffComponent->Deactivate();
		}
	}
}

/*
 * Burn 特效同 Stun：
 * Debuff 的 Tag 走 ASC 的 minimal 复制，而 minimal 数据带 COND_SkipOwner，
 * owner 自己那台机器永远收不到 Tag（只剩一条坏掉的 GE 列表通道）。
 * 所以 owner 端改由复制的 bIsBurned 驱动特效，服务器和其他客户端照旧走 Tag。
 */
void AAura_Character::OnRep_Burned()
{
	if (bIsBurned)
	{
		BurnDebuffComponent->Activate();
	}
	else
	{
		BurnDebuffComponent->Deactivate();
	}
}
