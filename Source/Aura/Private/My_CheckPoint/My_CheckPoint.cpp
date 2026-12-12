// Copyright ABiao


#include "My_CheckPoint/My_CheckPoint.h"

#include "Components/ArrowComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "My_GameMode/MyGameModeBase.h"
#include "My_Interraction/My_PlayerInterface.h"
#include "Net/UnrealNetwork.h"

AMy_CheckPoint::AMy_CheckPoint(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = false;

	/* 关卡里摆的 Actor 服务器和客户端各有一份，开复制才能把 bReached 推给客户端 */
	bReplicates = true;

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

	/* 点击后的落脚点，默认就在 Actor 原点，蓝图里按实际模型大小挪出来 ——
	 * 位置必须落在 NavMesh 上，否则寻路找不到路，人物原地不动 */
	MoveToComponent = CreateDefaultSubobject<UArrowComponent>("MoveToComponent");
	MoveToComponent->SetupAttachment(GetRootComponent());
	MoveToComponent->SetHiddenInGame(true);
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

	/* 只服务器处理。客户端本地改 bReached 会被服务器的复制覆盖，
	 * 表现就是「亮一下又灭」，所以状态只让服务器写，客户端靠 OnRep 点亮 */
	if (!HasAuthority()) return;

	/* 已经点亮过：世界状态不用再写，但主机玩家重新踩一次仍要更新出生点。
	 * 球体不再关碰撞（见 HandleGlowEffects），所以这个分支会反复进 ——
	 * 这就是「存档点可以重复使用」的实现方式 */
	if (bReached)
	{
		IMy_PlayerInterface::Execute_SaveProgress(OtherActor, PlayerStartTag);
		return;
	}

	bReached = true;

	/* 存世界：把 bReached 落盘。
	 * 和下面的 SaveProgress 顺序不敏感 —— 两者都是「从磁盘读最新档 → 只改自己那几个字段 → 写回」，
	 * 后跑的那个会读到前一个刚写的数据，不会互相覆盖 */
	if (AMyGameModeBase* MyGameMode = Cast<AMyGameModeBase>(UGameplayStatics::GetGameMode(this)))
	{
		MyGameMode->SaveWorldState(GetWorld());
	}

	/* PlayerStartTag 是 APlayerStart 自带的成员，关卡里每个存档点配一个唯一名字 */
	/* SaveProgress 内部会把标记写进存档并回填 GameInstance，死亡重生时 ChoosePlayerStart 靠它挑点 */
	IMy_PlayerInterface::Execute_SaveProgress(OtherActor, PlayerStartTag);

	HandleGlowEffects();
}

bool AMy_CheckPoint::ShouldLoadTransform_Implementation()
{
	/* 手摆的存档点位置不会变，没有 transform 要恢复。
	 * 返回 true 会走到 SetActorTransform，而 APlayerStart 的根胶囊是 Static，
	 * 动不了，每次读档刷两条 Mobility 警告 */
	return false;
}

void AMy_CheckPoint::LoadActor_Implementation()
{
	/* 此时 bReached 已经从 Bytes 反序列化回来了，按它点亮。
	 * 只有服务器会走到这里（LoadWorldState 只在服务器跑），客户端靠 OnRep */
	if (bReached)
	{
		HandleGlowEffects();
	}
}

void AMy_CheckPoint::OnRep_bReached()
{
	if (bReached)
	{
		HandleGlowEffects();
	}
}

void AMy_CheckPoint::HighlightActor()
{
	/* stencil 值在构造里已经设好，这里只开关 RenderCustomDepth。
	 * 已点亮的不再描边 —— 它已经没有可交互的内容了 */
	if (!bReached)
	{
		CheckpointMesh->SetRenderCustomDepth(true);
	}
}

void AMy_CheckPoint::UnHighlightActor()
{
	CheckpointMesh->SetRenderCustomDepth(false);
}

bool AMy_CheckPoint::GetMoveToLocation(FVector& OutLocation)
{
	OutLocation = MoveToComponent->GetComponentLocation();
	return true;
}

void AMy_CheckPoint::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AMy_CheckPoint, bReached);
}

void AMy_CheckPoint::HandleGlowEffects()
{
	/* 不关球体碰撞：关掉之后这个存档点就永远踩不到了。
	 * 客户端先点亮的话，主机连「重复存档」的机会都没有。
	 * 重复触发由 OnSphereOverlap 里的 bReached 分支兜住，不会重复写世界状态 */

	UMaterialInstanceDynamic* DynamicMaterialInstance = UMaterialInstanceDynamic::Create(CheckpointMesh->GetMaterial(0), this);
	CheckpointMesh->SetMaterial(0, DynamicMaterialInstance);
	CheckpointReached(DynamicMaterialInstance);
}
