// Copyright ABiao

#include "My_EffectActor/My_LootPickup.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/Pawn.h"
#include "Net/UnrealNetwork.h"
#include "My_Controler/My_AuraPlayerState.h"
#include "My_Controler/My_Aura_Controller.h"

AMy_LootPickup::AMy_LootPickup()
{
	PrimaryActorTick.bCanEverTick = false;

	/* 掉落物要复制到客户端，否则只有服务器能看见 */
	bReplicates = true;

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

	/* 稀有度光柱：引擎自带圆柱，材质在 My_BP_LootPickup 的 BeamMesh 上配（Additive + 参数 Color） */
	BeamMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BeamMesh"));
	BeamMesh->SetupAttachment(PickupSphere);
	BeamMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	BeamMesh->SetGenerateOverlapEvents(false);
	BeamMesh->SetRelativeLocation(FVector(0.f, 0.f, 60.f));
	BeamMesh->SetRelativeScale3D(FVector(0.30f, 0.30f, 1.2f));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> BeamMeshAsset(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (BeamMeshAsset.Succeeded())
	{
		BeamMesh->SetStaticMesh(BeamMeshAsset.Object);
	}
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

void AMy_LootPickup::InitPickup(const FDataTableRowHandle& InItemRow, int32 InCount)
{
	ItemRow = InItemRow;
	ItemId = InItemRow.RowName;
	Count = FMath::Max(1, InCount);

	/* 从物品表读地上模型和缩放：表里没配就保持蓝图默认网格 */
	if (const FMy_ItemRow* Row = GetItemRow())
	{
		WorldMeshAsset = Row->WorldMesh.LoadSynchronous();
		WorldScale = FMath::Max(0.01f, Row->WorldScale);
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

	if (BeamMID == nullptr)
	{
		BeamMID = BeamMesh->CreateDynamicMaterialInstance(0);
	}
	if (BeamMID != nullptr)
	{
		BeamMID->SetVectorParameterValue(TEXT("Color"), GetItemRarityColor(Rarity));
	}

	/* 稀有度越高，光柱越高（圆柱基础高 100，1.2 = 120cm） */
	float BeamHeight = 1.2f;
	switch (Rarity)
	{
	case EMy_ItemRarity::Uncommon: BeamHeight = 1.4f;
		break;
	case EMy_ItemRarity::Rare: BeamHeight = 1.6f;
		break;
	case EMy_ItemRarity::Epic: BeamHeight = 1.8f;
		break;
	case EMy_ItemRarity::Legendary: BeamHeight = 2.0f;
		break;
	default: break;
	}
	BeamMesh->SetRelativeScale3D(FVector(0.30f, 0.30f, BeamHeight));
	/* 圆柱默认高 100、中心在原点：把中心抬到半高，让底边贴地 */
	BeamMesh->SetRelativeLocation(FVector(0.f, 0.f, BeamHeight * 50.f));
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
