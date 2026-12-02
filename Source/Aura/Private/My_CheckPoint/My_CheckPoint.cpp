// Copyright ABiao


#include "My_CheckPoint/My_CheckPoint.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "My_Interraction/My_PlayerInterface.h"

AMy_CheckPoint::AMy_CheckPoint(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = false;

	CheckpointMesh = CreateDefaultSubobject<UStaticMeshComponent>("CheckpointMesh");
	CheckpointMesh->SetupAttachment(GetRootComponent());
	/* 存档点本体当实体用：挡住玩家，Sphere 半径在蓝图里调大一点就能套住它 */
	CheckpointMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CheckpointMesh->SetCollisionResponseToAllChannels(ECR_Block);
	CheckpointMesh->SetCustomDepthStencilValue(CustomDepthStencilOverride);

	Sphere = CreateDefaultSubobject<USphereComponent>("Sphere");
	Sphere->SetupAttachment(CheckpointMesh);
	Sphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Sphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	Sphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
}

void AMy_CheckPoint::BeginPlay()
{
	Super::BeginPlay();

	if (bBindOverlapCallback)
	{
		Sphere->OnComponentBeginOverlap.AddDynamic(this, &AMy_CheckPoint::OnSphereOverlap);
	}
}

void AMy_CheckPoint::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                     UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
                                     const FHitResult& SweepResult)
{
	/* 只认玩家：敌人踩进来不该改写出生点 */
	if (!IsValid(OtherActor) || !OtherActor->Implements<UMy_PlayerInterface>()) return;

	bReached = true;

	/* PlayerStartTag 是 APlayerStart 自带的成员，关卡里每个存档点配一个唯一名字 */
	/* SaveProgress 内部会把标记写进存档并回填 GameInstance，死亡重生时 ChoosePlayerStart 靠它挑点 */
	IMy_PlayerInterface::Execute_SaveProgress(OtherActor, PlayerStartTag);

	HandleGlowEffects();
}

void AMy_CheckPoint::HandleGlowEffects()
{
	/* 点亮后就不再触发，避免站着不动也反复走一遍存档 */
	Sphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	UMaterialInstanceDynamic* DynamicMaterialInstance = UMaterialInstanceDynamic::Create(CheckpointMesh->GetMaterial(0), this);
	CheckpointMesh->SetMaterial(0, DynamicMaterialInstance);
	CheckpointReached(DynamicMaterialInstance);
}
