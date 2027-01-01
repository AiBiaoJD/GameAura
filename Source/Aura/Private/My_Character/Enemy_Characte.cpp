// Copyright ABiao

#include "My_Character/Enemy_Characte.h"
#include "AbilitySystemComponent.h"
#include "DrawDebugHelpers.h"
#include "My_AuraGamePlayTags_Singleton.h"
#include "Aura/Aura.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Animation/AnimInstance.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "Aura/Public/My_AbilitySystem/My_AuraAbilitySystemComponent.h"
#include "Aura/Public/My_AbilitySystem/My_AuraAbilitySystemLibrary.h"
#include "Aura/Public/My_AbilitySystem/My_AuraAttributeSet.h"
#include "My_AI/My_AuraAIController.h"
#include "Engine/World.h"
#include "My_GameMode/My_GameState.h"
#include "My_AbilitySystem/Data/My_LootTable.h"
#include "My_EffectActor/My_LootPickup.h"

bool AEnemy_Characte::CanBeInterruptedByPoise(float PoiseDamage) const
{
	const UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	const bool bEnraged = ASC != nullptr && ASC->HasMatchingGameplayTag(FMy_AuraGameplayTags::GetInstance().My_State_Enraged);
	const float Threshold = bEnraged ? EnragedPoiseThreshold : PoiseThreshold;
	return PoiseDamage >= Threshold;
}

void AEnemy_Characte::HighlightActor()
{
	/*
	 * Post Progress: Depth-Stencil一个单独的深度缓冲区，用于存储特定物体的深度信息。与主深度缓冲区不同，它可以独立于场景的其他部分进行处理。
	 * 当我们悬停鼠标到敌人,就启动深度缓冲区；没悬停就不启动深度缓冲区
	 * 启动后就可以设置CustomDepth Stencil Value来显示轮廓
	 * 当然这个轮廓是在Post Progress下面的Material中设置的
	 */

	GetMesh()->SetRenderCustomDepth(true);
	GetMesh()->SetCustomDepthStencilValue(CUSTOM_DEPTH_RED);
	Weapon->SetRenderCustomDepth(true);
	Weapon->SetCustomDepthStencilValue(CUSTOM_DEPTH_RED);
}

void AEnemy_Characte::UnHighlightActor()
{
	// 不启用 Custom Depth
	GetMesh()->SetRenderCustomDepth(false);
	Weapon->SetRenderCustomDepth(false);
}

int32 AEnemy_Characte::GetPlayerLevel_Implementation()
{
	return Level;
}

void AEnemy_Characte::Die(const FVector& DeathImpulse)
{
	SetLifeSpan(LifeSpan);
	if (AuraAIController)
		AuraAIController->GetBlackboardComponent()->SetValueAsBool(FName("Dead"), true);

	/* 掉落只在服务器掷：客户端没有 GameMode，也拿不到掉落表 */
	if (HasAuthority())
	{
		SpawnLoot();
	}

	Super::Die(DeathImpulse);
}

void AEnemy_Characte::SpawnLoot()
{
	/* 1) 按自己的类去掉落表里找行：表里没配这只怪 → 不掉落 */
	const FMy_LootTableRow* LootRow = UMy_AuraAbilitySystemLibrary::FindLootRowForEnemy(this, GetClass());
	if (LootRow == nullptr) return;

	/* 2) 掷掉落结果：纯规则函数，不碰世界，方便单独测试 */
	FRandomStream RandomStream(FMath::Rand());
	const TArray<FMy_LootDrop> Drops = UMy_AuraAbilitySystemLibrary::RollLoot(*LootRow, Level, RandomStream);
	if (Drops.Num() == 0) return;

	/* 3) 按物品表里的 PickupClass 在尸体周围散开生成掉落物 */
	UDataTable* ItemTable = UMy_AuraAbilitySystemLibrary::GetItemTable(this);
	if (ItemTable == nullptr) return;

	const float CapsuleHalfHeight = GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	const FVector BaseLocation = GetActorLocation() - FVector(0.f, 0.f, CapsuleHalfHeight); // 落到脚底

	/* 散布半径/高度：优先用 GameState 的统一配置（BP_MyGameState 里改一次全材料生效），
	 * 开关关掉或没配时回退到掉落表这一行的 SpawnRadius / SpawnHeight */
	const AMy_GameState* GameState = GetWorld() ? GetWorld()->GetGameState<AMy_GameState>() : nullptr;
	const bool bUseDefaultLootConfig = GameState != nullptr && GameState->bUseDefaultLootVisual;
	const float SpawnRadius = FMath::Max(0.f, bUseDefaultLootConfig ? GameState->LootSpawnRadius : LootRow->SpawnRadius);
	const float SpawnHeight = FMath::Max(0.f, bUseDefaultLootConfig ? GameState->LootDropHeight : LootRow->SpawnHeight);
	const bool bDrawDebug = LootRow->bDebugDrawSpawn;

	/* 找地面：从脚底上方往下射线（只打静态物体），掉落物生成在地面上方 SpawnHeight 处，再由 Pickup 自己落到地面 */
	float GroundZ = BaseLocation.Z;
	{
		FHitResult GroundHit;
		const FVector TraceStart = BaseLocation + FVector(0.f, 0.f, 50.f);
		const FVector TraceEnd = BaseLocation - FVector(0.f, 0.f, 500.f);
		FCollisionQueryParams Params(SCENE_QUERY_STAT(SpawnLootGround), false, this);
		if (GetWorld()->LineTraceSingleByChannel(GroundHit, TraceStart, TraceEnd, ECC_WorldStatic, Params))
		{
			GroundZ = GroundHit.Location.Z;
		}
	}

	for (const FMy_LootDrop& Drop : Drops)
	{
		if (Drop.ItemRow.RowName.IsNone()) continue;

		const FMy_ItemRow* ItemRow = ItemTable->FindRow<FMy_ItemRow>(Drop.ItemRow.RowName, TEXT("AEnemy_Characte::SpawnLoot"));
		if (ItemRow == nullptr || ItemRow->PickupClass == nullptr) continue;

		const FVector Offset = FVector(FMath::FRandRange(-SpawnRadius, SpawnRadius), FMath::FRandRange(-SpawnRadius, SpawnRadius), 0.f);
		const FVector SpawnLocation = FVector(BaseLocation.X, BaseLocation.Y, GroundZ + SpawnHeight) + Offset;
		AActor* PickupActor = GetWorld()->SpawnActor<AActor>(ItemRow->PickupClass, SpawnLocation, FRotator::ZeroRotator);

		if (bDrawDebug)
		{
			DrawDebugSphere(GetWorld(), SpawnLocation, 25.f, 12, FColor::Yellow, false, 5.f);
		}

		/* 材料类拾取物要把「哪件物品、几个」写进去；药水蓝图不是 AMy_LootPickup，跳过即可 */
		if (AMy_LootPickup* LootPickup = Cast<AMy_LootPickup>(PickupActor))
		{
			LootPickup->InitPickup(Drop.ItemRow, Drop.Count);
		}
	}
}

void AEnemy_Characte::SetCombatTarget_Implementation(AActor* InCombatTarget)
{
	CombatTarget = InCombatTarget;
}

AActor* AEnemy_Characte::GetCombatTarget_Implementation()
{
	return CombatTarget;
}

AEnemy_Characte::AEnemy_Characte()
{
	/*
	ECC_Visibility 是 Unreal Engine 中的一个内置碰撞通道（Collision Channel），专门用于处理与 可见性Visibility） 相关的碰撞检测。
	它通常用于光线追踪（Line Trace）、鼠标点击检测等场景，用来检测对象是否可见或可交互。
	Visibility 通道 设置为 Block，射线会命中该对象，并返回对象信息
	*
	*/
	GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	// My_ExcludePlayer 是鼠标射线的「只打地面」通道，敌人身上所有部件都忽略，
	// 否则 MagicCircle 会贴在胶囊/网格表面，鼠标扫过时位置来回跳
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_MyExcludePlayer, ECR_Ignore);
	GetMesh()->SetCollisionResponseToChannel(ECC_MyExcludePlayer, ECR_Ignore);

	//GAS
	AbilitySystemComponent = CreateDefaultSubobject<UMy_AuraAbilitySystemComponent
	>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);

	//设置转向
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	GetCharacterMovement()->bOrientRotationToMovement = true; //移动使用
	GetCharacterMovement()->bUseControllerDesiredRotation = false; //攻击使用
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);

	BaseWalkSpeed = 250.f;

	AttributeSet = CreateDefaultSubobject<UMy_AuraAttributeSet>("AttributeSet");

	HealthBar = CreateDefaultSubobject<UWidgetComponent>("HealthBar");
	HealthBar->SetupAttachment(GetRootComponent());
}

void AEnemy_Characte::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (!HasAuthority()) return;
	AuraAIController = Cast<AMy_AuraAIController>(NewController);

	// 没配 AI（AIControllerClass 不是 My_BP_AuraAIController，或 BehaviorTree 为空）→ 直接返回，别空指针崩
	if (AuraAIController == nullptr || BehaviorTree == nullptr)
	{
		return;
	}

	AuraAIController->GetBlackboardComponent()->InitializeBlackboard(*BehaviorTree->BlackboardAsset);
	AuraAIController->RunBehaviorTree(BehaviorTree);
	AuraAIController->GetBlackboardComponent()->SetValueAsBool(FName("HitReacting"), false);
	AuraAIController->GetBlackboardComponent()->SetValueAsBool(FName("RangeAttack"), CharacterClass != EMy_CharacterClass::Warrior);
	AuraAIController->GetBlackboardComponent()->SetValueAsFloat(FName("CombatDistance"), CombatDistance);
}

void AEnemy_Characte::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	/*
	 * 蓝图子类（BP_Goblin / My_BP_Demon_* 等）只要动过 Collision，整个 BodyInstance
	 * 就会被快照进子类资产，构造函数里对 CDO 的设置不会跟过来。
	 * 这里在实例初始化后强制再设一次，保证所有子类实例都忽略 My_ExcludePlayer。
	 */
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_MyExcludePlayer, ECR_Ignore);
	GetMesh()->SetCollisionResponseToChannel(ECC_MyExcludePlayer, ECR_Ignore);
}

void AEnemy_Characte::BeginPlay()
{
	Super::BeginPlay();
	GetCharacterMovement()->MaxWalkSpeed = BaseWalkSpeed;
	My_InitAbilityActorInfo();

	/*
	 * 血量UI WidgetController部分
	 */

	// SetWidgetController,因为里面是对委托绑定（也可以后绑定,但绑定后要广播初始值,保证UI正确）
	// 用 Cast + 判空而不是 CastChecked：蓝图没填 HealthBar 的 Widget Class 时（比如新建的 Boss 蓝图）不崩
	if (UMy_AuraUserWidget* AuraUserWidget = HealthBar ? Cast<UMy_AuraUserWidget>(HealthBar->GetUserWidgetObject()) : nullptr)
	{
		AuraUserWidget->SetWidgetController(this);
	}

	// 初始化widgetController,里面是对委托的广播
	if (UMy_AuraAttributeSet* AuraAS = Cast<UMy_AuraAttributeSet>(AttributeSet))
	{
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(AuraAS->GetHealthAttribute()).AddLambda([this](const FOnAttributeChangeData& Data)
		{
			OnHealthChanged.Broadcast(Data.NewValue);
		});

		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(AuraAS->GetMaxHealthAttribute()).AddLambda([this](const FOnAttributeChangeData& Data)
		{
			OnMaxHealthChanged.Broadcast(Data.NewValue);
		});

		// 广播初始值
		OnHealthChanged.Broadcast(AuraAS->GetHealth());
		OnMaxHealthChanged.Broadcast(AuraAS->GetMaxHealth());
	}

	/*
	 * Hit React 部分
	*/
	AbilitySystemComponent->RegisterGameplayTagEvent(FMy_AuraGameplayTags::GetInstance().My_EffectGranted_HitReact, EGameplayTagEventType::NewOrRemoved).AddUObject(
		this,
		&AEnemy_Characte::HitReatTagChanged
	);
}

void AEnemy_Characte::HitReatTagChanged(const FGameplayTag Tag, int32 NewCount)
{
	bHitReacting = NewCount > 0;
	GetCharacterMovement()->MaxWalkSpeed = bHitReacting ? 0.f : BaseWalkSpeed;

	if (AuraAIController && AuraAIController->GetBlackboardComponent())
	{
		AuraAIController->GetBlackboardComponent()->SetValueAsBool(FName("HitReacting"), bHitReacting);
	}
}

void AEnemy_Characte::StunTagChanged(const FGameplayTag CallBackTag, int32 NewCount)
{
	Super::StunTagChanged(CallBackTag, NewCount);

	// 服务器：进入眩晕时打断正在播的受击蒙太奇
	if (bIsStunned)
	{
		StopStunMontages();
	}

	if (AuraAIController && AuraAIController->GetBlackboardComponent())
	{
		AuraAIController->GetBlackboardComponent()->SetValueAsBool(FName("bStunned"), NewCount > 0);
	}
}

void AEnemy_Characte::OnRep_Stunned()
{
	// 客户端：bIsStunned 复制过来后，本地也要打断正在播的蒙太奇
	// （动画表现只归客户端管，服务器那边的 Montage_Stop 不会同步过来）
	if (bIsStunned)
	{
		StopStunMontages();
	}
}

void AEnemy_Characte::StopStunMontages()
{
	if (USkeletalMeshComponent* MeshComp = GetMesh())
	{
		if (UAnimInstance* AnimInst = MeshComp->GetAnimInstance())
		{
			AnimInst->Montage_Stop(0.1f);
		}
	}
}

void AEnemy_Characte::My_InitAbilityActorInfo()
{
	AbilitySystemComponent->InitAbilityActorInfo(this, this);
	Cast<UMy_AuraAbilitySystemComponent>(AbilitySystemComponent)->AbilityActorInfoSet();

	InitializeDefaultAttribute();

	AbilitySystemComponent->RegisterGameplayTagEvent(FMy_AuraGameplayTags::GetInstance().My_Debuff_Stun, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &AEnemy_Characte::StunTagChanged);
	// ★ 广播"ASC 已就绪"（和玩家一致，见 Aura_Character.cpp:My_InitAbilityActorInfo 的说明）
	//   敌人的 ASC 在构造函数里就创建了，通常组件 BeginPlay 时已经就绪，
	//   但两条路径都覆盖更稳妥 —— 组件那边是 if/else，不会重复注册。
	OnASCRegistered.Broadcast(AbilitySystemComponent);
}

// 初始化敌人的Attribute和Ability 从DataAsset中
void AEnemy_Characte::InitializeDefaultAttribute() const
{
	if (HasAuthority())
	{
		UMy_AuraAbilitySystemLibrary::GiveDefaultAttributes(this, CharacterClass, Level, AbilitySystemComponent);

		UMy_AuraAbilitySystemLibrary::GiveStartupAbilities(this, AbilitySystemComponent, CharacterClass);
	}
}
