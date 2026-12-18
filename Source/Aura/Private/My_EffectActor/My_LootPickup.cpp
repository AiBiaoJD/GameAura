// Copyright ABiao

#include "My_EffectActor/My_LootPickup.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "My_GameMode/My_GameState.h"
#include "My_AbilitySystem/Data/My_LootBeamStyle.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/Pawn.h"
#include "Net/UnrealNetwork.h"
#include "My_Controler/My_AuraPlayerState.h"
#include "My_Controler/My_Aura_Controller.h"

AMy_LootPickup::AMy_LootPickup()
{
	/* 只有生成后的下落动画需要 Tick，平时关掉 */
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	/* 掉落物要复制到客户端，否则只有服务器能看见 */
	bReplicates = true;
	/* 位置不复制：生成位置靠初始复制给客户端，下落两端各自按同一公式算，避免服务器/客户端互相覆盖 */
	SetReplicateMovement(false);

	PickupSphere = CreateDefaultSubobject<USphereComponent>(TEXT("PickupSphere"));
	SetRootComponent(PickupSphere);
	PickupSphere->InitSphereRadius(60.f);
	/* 只负责检测玩家碰到：不挡路、不挡射线 */
	PickupSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	PickupSphere->SetCollisionObjectType(ECC_WorldDynamic);
	PickupSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	PickupSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	PickupSphere->SetGenerateOverlapEvents(true);
	PickupSphere->OnComponentBeginOverlap.AddDynamic(this, &AMy_LootPickup::OnPickupSphereOverlap);

	PickupMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PickupMesh"));
	PickupMesh->SetupAttachment(PickupSphere);
	PickupMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PickupMesh->SetGenerateOverlapEvents(false);

	/* 靠近检测球：比拾取球大得多，玩家走近就显示拾取列表（半径在蓝图组件里可调） */
	NearbySphere = CreateDefaultSubobject<USphereComponent>(TEXT("NearbySphere"));
	NearbySphere->SetupAttachment(PickupSphere);
	NearbySphere->InitSphereRadius(500.f);
	NearbySphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	NearbySphere->SetCollisionObjectType(ECC_WorldDynamic);
	NearbySphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	NearbySphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	NearbySphere->SetGenerateOverlapEvents(true);
	NearbySphere->OnComponentBeginOverlap.AddDynamic(this, &AMy_LootPickup::OnNearbyBeginOverlap);
	NearbySphere->OnComponentEndOverlap.AddDynamic(this, &AMy_LootPickup::OnNearbyEndOverlap);

	/* 稀有度光柱：引擎自带圆锥（底粗顶尖，像光束），材质在 My_BP_LootPickup 的 BeamMesh 上配（Additive + 参数 Color） */
	BeamMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BeamMesh"));
	BeamMesh->SetupAttachment(PickupSphere);
	BeamMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	BeamMesh->SetGenerateOverlapEvents(false);
	BeamMesh->SetRelativeLocation(FVector(0.f, 0.f, 45.f));
	BeamMesh->SetRelativeScale3D(FVector(0.14f, 0.14f, 0.9f));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> BeamMeshAsset(TEXT("/Engine/BasicShapes/Cone.Cone"));
	if (BeamMeshAsset.Succeeded())
	{
		BeamMesh->SetStaticMesh(BeamMeshAsset.Object);
	}

	/* 地面光晕：照亮光柱脚下的地面，颜色在 ApplyRarityVisual 里按稀有度设置 */
	GlowLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("GlowLight"));
	GlowLight->SetupAttachment(PickupSphere);
	GlowLight->SetRelativeLocation(FVector(0.f, 0.f, 20.f));
	GlowLight->SetIntensity(350.f);
	GlowLight->SetAttenuationRadius(260.f);
	GlowLight->SetCastShadows(false);
}

void AMy_LootPickup::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AMy_LootPickup, ItemId);
	DOREPLIFETIME(AMy_LootPickup, Count);
	DOREPLIFETIME(AMy_LootPickup, WorldMeshAsset);
	DOREPLIFETIME(AMy_LootPickup, WorldScale);
	DOREPLIFETIME(AMy_LootPickup, Rarity);
}

void AMy_LootPickup::BeginPlay()
{
	Super::BeginPlay();
	StartFall();
}

void AMy_LootPickup::StartFall()
{
	if (GetWorld() == nullptr) return;

	/* 从当前位置往下找地面（只打静态物体）：生成点在地面上方时，做一段自由落体 */
	const FVector Start = GetActorLocation();
	FHitResult Hit;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(LootFallGround), false, this);
	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, Start - FVector(0.f, 0.f, 500.f), ECC_WorldStatic, Params))
	{
		FallGroundZ = Hit.Location.Z;
	}
	else
	{
		FallGroundZ = Start.Z;
	}

	FallStartZ = Start.Z;
	if (FallStartZ - FallGroundZ < 5.f)
	{
		/* 已经在地面：不用下落 */
		bFalling = false;
		SetActorTickEnabled(false);
		return;
	}

	bFalling = true;
	FallStartTime = GetWorld()->GetTimeSeconds();
	SetActorTickEnabled(true);
}

void AMy_LootPickup::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!bFalling || GetWorld() == nullptr) return;

	/* 简单重力下落：z = z0 - 0.5 * g * t²（g = 980 cm/s²） */
	const float T = GetWorld()->GetTimeSeconds() - FallStartTime;
	const float Z = FallStartZ - 0.5f * 980.f * T * T;

	FVector Location = GetActorLocation();
	if (Z <= FallGroundZ)
	{
		Location.Z = FallGroundZ;
		SetActorLocation(Location);
		bFalling = false;
		SetActorTickEnabled(false);
		return;
	}
	Location.Z = Z;
	SetActorLocation(Location);
}

void AMy_LootPickup::InitPickup(const FDataTableRowHandle& InItemRow, int32 InCount)
{
	ItemRow = InItemRow;
	ItemId = InItemRow.RowName;
	Count = FMath::Max(1, InCount);

	/* 材料类掉落物统一表现：GameState 里配一次（模型/缩放），所有材料共用；
	 * 开关关掉或没配统一模型时，回退到物品表每行的 WorldMesh / WorldScale */
	const FMy_ItemRow* Row = GetItemRow();
	bool bUsedDefaultVisual = false;
	if (const UWorld* World = GetWorld())
	{
		if (const AMy_GameState* GameState = World->GetGameState<AMy_GameState>())
		{
			if (GameState->bUseDefaultLootVisual && GameState->DefaultLootMesh != nullptr)
			{
				WorldMeshAsset = GameState->DefaultLootMesh;
				WorldScale = FMath::Max(0.01f, GameState->DefaultLootScale);
				bUsedDefaultVisual = true;
			}
		}
	}
	if (!bUsedDefaultVisual && Row != nullptr)
	{
		WorldMeshAsset = Row->WorldMesh.LoadSynchronous();
		WorldScale = FMath::Max(0.01f, Row->WorldScale);
	}
	if (Row != nullptr)
	{
		Rarity = Row->Rarity;
	}

	ApplyPickupVisual();
	ApplyRarityVisual();
	
	OnPickupDataChanged();

	/* 延迟拾取：防止掉落物在玩家脚边生成时立刻被吸走，看不见 */
	PickupEnableTime = (GetWorld() != nullptr) ? GetWorld()->GetTimeSeconds() + PickupDelay : 0.f;

	/* 服务器 SpawnActor 时 Overlap 就可能已经触发（玩家本来就站在旁边），那时 ItemId 还是空的，
	 * 列表会记成一条空条目；这里数据写完补刷一次（服务器设值不会触发 OnRep，只能手动刷） */
	if (AMy_Aura_Controller* AuraController = NearbyController.Get())
	{
		AuraController->RefreshNearbyLoot();
	}
}

void AMy_LootPickup::ApplyPickupVisual()
{
	if (PickupMesh == nullptr) return;

	if (WorldMeshAsset != nullptr)
	{
		PickupMesh->SetStaticMesh(WorldMeshAsset);
	}
	PickupMesh->SetRelativeScale3D(FVector(FMath::Max(0.01f, WorldScale)));
}


void AMy_LootPickup::ApplyRarityVisual()
{
	if (BeamMesh == nullptr) return;

	/* 默认样式（GameState 没配 DA_LootBeamStyle 时兜底） */
	FLinearColor Color = GetItemRarityColor(Rarity);
	float BeamHeight = 0.9f;
	float BeamRadius = 0.14f;
	switch (Rarity)
	{
	case EMy_ItemRarity::Uncommon: BeamHeight = 1.0f;
		break;
	case EMy_ItemRarity::Rare: BeamHeight = 1.1f;
		break;
	case EMy_ItemRarity::Epic: BeamHeight = 1.25f;
		break;
	case EMy_ItemRarity::Legendary: BeamHeight = 1.4f;
		BeamRadius = 0.16f;
		break;
	default: break;
	}
	float GlowIntensity = 350.f;
	float GlowRadius = 260.f;

	/* 统一配置：BP_MyGameState 的 LootBeamStyle 指向 DA_LootBeamStyle 时，按稀有度读配置 */
	if (const UWorld* World = GetWorld())
	{
		if (const AMy_GameState* GameState = World->GetGameState<AMy_GameState>())
		{
			if (const UMy_LootBeamStyle* StyleAsset = GameState->LootBeamStyle)
			{
				const FMy_LootBeamRarityStyle& Style = StyleAsset->GetStyle(Rarity);
				Color = Style.Color;
				BeamHeight = Style.BeamHeight;
				BeamRadius = Style.BeamRadius;
				GlowIntensity = StyleAsset->GlowIntensity;
				GlowRadius = StyleAsset->GlowRadius;
			}
		}
	}

	if (BeamMID == nullptr)
	{
		BeamMID = BeamMesh->CreateDynamicMaterialInstance(0);
	}
	if (BeamMID != nullptr)
	{
		BeamMID->SetVectorParameterValue(TEXT("Color"), Color);
	}

	/* 圆锥基础高 100、底面半径 50：缩放 (BeamRadius, BeamRadius, BeamHeight) */
	BeamMesh->SetRelativeScale3D(FVector(BeamRadius, BeamRadius, BeamHeight));
	/* 中心抬到半高，让底边贴地 */
	BeamMesh->SetRelativeLocation(FVector(0.f, 0.f, BeamHeight * 50.f));

	/* 地面光晕颜色/强度/半径跟稀有度和全局配置走 */
	if (GlowLight != nullptr)
	{
		GlowLight->SetLightColor(Color);
		GlowLight->SetIntensity(GlowIntensity);
		GlowLight->SetAttenuationRadius(GlowRadius);
	}
}

void AMy_LootPickup::OnRep_WorldMeshAsset()
{
	ApplyPickupVisual();
}

void AMy_LootPickup::OnRep_WorldScale()
{
	ApplyPickupVisual();
}

void AMy_LootPickup::OnRep_Rarity()
{
	ApplyRarityVisual();
}

void AMy_LootPickup::OnRep_ItemId()
{
	/* 客户端靠 OnRep 初始化外观：Common 的 Rarity 和默认值相同不会复制，OnRep_Rarity 不会触发，
	 * 所以这里统一刷一遍外观（非 Common 时 OnRep_Rarity 还会再刷一次，结果一致） */
	ApplyPickupVisual();
	ApplyRarityVisual();

	OnPickupDataChanged();

	/* ItemId 比 Overlap 晚到的情况下（客户端刚生成就被登记），补刷一次列表 */
	if (AMy_Aura_Controller* AuraController = NearbyController.Get())
	{
		AuraController->RefreshNearbyLoot();
	}
}

const FMy_ItemRow* AMy_LootPickup::GetItemRow() const
{
	if (!ItemRow.DataTable || ItemRow.RowName.IsNone()) return nullptr;
	return ItemRow.DataTable->FindRow<FMy_ItemRow>(ItemRow.RowName, TEXT("AMy_LootPickup::GetItemRow"));
}

FText AMy_LootPickup::GetDisplayName() const
{
	if (const FMy_ItemRow* Row = GetItemRow())
	{
		if (!Row->DisplayName.IsEmpty()) return Row->DisplayName;
	}
	return FText::FromName(ItemId);
}


void AMy_LootPickup::OnPickupSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	/* 入包只在服务器做：客户端也有这个 Actor，但客户端 overlap 什么都不干 */
	if (!HasAuthority() || bPickedUp || OtherActor == nullptr) return;

	/* 生成后的一小段时间内不允许拾取 */
	if (GetWorld() != nullptr && GetWorld()->GetTimeSeconds() < PickupEnableTime) return;

	/* 只让玩家捡：敌人没有 PlayerState */
	APawn* OtherPawn = Cast<APawn>(OtherActor);
	if (OtherPawn == nullptr) return;
	AMy_AuraPlayerState* PlayerState = OtherPawn->GetPlayerState<AMy_AuraPlayerState>();
	if (PlayerState == nullptr) return;

	bPickedUp = true;

	/* 1) 进背包（服务器改，Inventory 靠属性复制同步到客户端） */
	PlayerState->AddItem(ItemId, Count);

	/* 2) 捡完销毁（拾取列表的条目由客户端 EndPlay 时移除） */
	Destroy();
}

void AMy_LootPickup::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	/* 被捡走销毁时，把自己从本地 Controller 的拾取列表里移除 */
	if (AMy_Aura_Controller* AuraController = NearbyController.Get())
	{
		AuraController->RemoveNearbyLoot(this);
	}
	NearbyController = nullptr;

	Super::EndPlay(EndPlayReason);
}

void AMy_LootPickup::OnNearbyBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor == nullptr) return;

	/* 只登记本地玩家的 Controller（主机自己、或客户端自己的角色） */
	APawn* OtherPawn = Cast<APawn>(OtherActor);
	if (OtherPawn == nullptr) return;
	AMy_Aura_Controller* AuraController = Cast<AMy_Aura_Controller>(OtherPawn->GetController());
	if (AuraController == nullptr || !AuraController->IsLocalController()) return;

	NearbyController = AuraController;
	AuraController->AddNearbyLoot(this);
}

void AMy_LootPickup::OnNearbyEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor == nullptr) return;

	APawn* OtherPawn = Cast<APawn>(OtherActor);
	if (OtherPawn == nullptr) return;
	AMy_Aura_Controller* AuraController = Cast<AMy_Aura_Controller>(OtherPawn->GetController());
	if (AuraController == nullptr || !AuraController->IsLocalController()) return;

	AuraController->RemoveNearbyLoot(this);
	if (NearbyController.Get() == AuraController)
	{
		NearbyController = nullptr;
	}
}
