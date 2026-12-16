// Copyright ABiao

#include "My_EffectActor/My_LootPickup.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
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
}

void AMy_LootPickup::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AMy_LootPickup, ItemId);
	DOREPLIFETIME(AMy_LootPickup, Count);
	DOREPLIFETIME(AMy_LootPickup, WorldMeshAsset);
	DOREPLIFETIME(AMy_LootPickup, WorldScale);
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
	}

	ApplyPickupVisual();
	OnPickupDataChanged();

	/* 延迟拾取：防止掉落物在玩家脚边生成时立刻被吸走，看不见 */
	PickupEnableTime = (GetWorld() != nullptr) ? GetWorld()->GetTimeSeconds() + PickupDelay : 0.f;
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

void AMy_LootPickup::OnRep_WorldMeshAsset()
{
	ApplyPickupVisual();
}

void AMy_LootPickup::OnRep_WorldScale()
{
	ApplyPickupVisual();
}

void AMy_LootPickup::OnRep_ItemId()
{
	OnPickupDataChanged();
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

	/* 2) 提示：和伤害数字 / 死亡 UI 一样，走 Controller 的 Client RPC，只发给捡东西的玩家 */
	if (AMy_Aura_Controller* AuraController = Cast<AMy_Aura_Controller>(PlayerState->GetPlayerController()))
	{
		AuraController->ClientShowLootToast(GetDisplayName().ToString(), Count);
	}

	/* 3) 捡完销毁 */
	Destroy();
}
