// Copyright ABiao


#include "My_WorldActor/My_Chest.h"

#include "Aura/Aura.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TimelineComponent.h"
#include "Curves/CurveFloat.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "My_GameMode/MyGameModeBase.h"
#include "My_Interraction/My_PlayerInterface.h"
#include "Net/UnrealNetwork.h"

AMy_Chest::AMy_Chest()
{
	/* 动画由 Timeline 组件自己推进，不需要 Actor Tick */
	PrimaryActorTick.bCanEverTick = false;

	/* 关卡里摆的 Actor 两端各有一份，开复制才能把 bOpened 推给客户端 */
	bReplicates = true;

	/* 用一个空根，让箱体和盖子平级 —— 盖子挂在箱体下面会继承它的缩放，
	 * 素材调过缩放的话盖子会跟着变形 */
	RootScene = CreateDefaultSubobject<USceneComponent>("Root");
	SetRootComponent(RootScene);

	ChestMesh = CreateDefaultSubobject<UStaticMeshComponent>("ChestMesh");
	ChestMesh->SetupAttachment(RootScene);
	ChestMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	ChestMesh->SetCollisionResponseToAllChannels(ECR_Block);
	ChestMesh->SetCustomDepthStencilValue(CUSTOM_DEPTH_TAN);

	/* 盖子不参与碰撞，纯装饰。挡人的活交给 ChestMesh */
	LidMesh = CreateDefaultSubobject<UStaticMeshComponent>("LidMesh");
	LidMesh->SetupAttachment(RootScene);
	LidMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	/* 盖子是独立组件，stencil 值不会从箱体继承 —— 漏了这行，描边只有下半截 */
	LidMesh->SetCustomDepthStencilValue(CUSTOM_DEPTH_TAN);

	Sphere = CreateDefaultSubobject<USphereComponent>("Sphere");
	Sphere->SetupAttachment(RootScene);
	Sphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Sphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	Sphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	LidTimeline = CreateDefaultSubobject<UTimelineComponent>("LidTimeline");
}

void AMy_Chest::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	/* 必须在这里读，不能放 BeginPlay：
	 * 读档由角色 PossessedBy 触发，而本地玩家的 Possess 早于关卡 Actor 的 BeginPlay。
	 * 放 BeginPlay 的话，LoadActor 会先拿 LidClosedRotation 的默认值 0 算一次，
	 * 把盖子转到 90；随后 BeginPlay 又把这个 90 记成关盖基准 —— 结果 90 变 180。
	 * PostInitializeComponents 早于 Login，所以这里的值一定是蓝图配的原始朝向 */
	LidClosedRotation = LidMesh->GetRelativeRotation();
	bVisualInitialized = true;
}

void AMy_Chest::BeginPlay()
{
	Super::BeginPlay();

	/* 曲线是蓝图里建的资产。忘了配不崩，播动画时会退化成直接到位 */
	if (LidCurve)
	{
		FOnTimelineFloat LidProgress;
		LidProgress.BindUFunction(this, FName("HandleLidProgress"));
		LidTimeline->AddInterpFloat(LidCurve, LidProgress);
	}

	Sphere->OnComponentBeginOverlap.AddDynamic(this, &AMy_Chest::OnSphereOverlap);

	/* 记下进入关卡的时刻：客户端的初始复制（读档 / 中途加入）一定落在
	 * 这之后极短时间内，OnRep_bOpened 靠它区分「初始复制」和「游戏内开箱」 */
	BeginPlayTime = GetWorld()->GetTimeSeconds();

	/* 进关卡时按当前状态摆一次：新档时 bOpened 还是 false，这里什么都不改；
	 * 读档时 LoadActor 已经摆好了，这里等于再确认一次 */
	SetLidInstant();
}

void AMy_Chest::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
                                const FHitResult& SweepResult)
{
	/* 只认玩家：敌人踩进来不该开箱 */
	if (!IsValid(OtherActor) || !OtherActor->Implements<UMy_PlayerInterface>()) return;

	/* 状态只让服务器写。客户端本地改会被复制覆盖，表现是「开一下又合上」 */
	if (!HasAuthority()) return;

	/* 开过就不再触发。不关 Sphere 碰撞 —— 关了以后想加「重复查看」就没退路，
	 * 一个 bool 判断足够 */
	if (bOpened) return;

	bOpened = true;

	/* 动画走 Multicast：服务器自己也要播，而 OnRep 只在客户端调 */
	Multicast_PlayLidAnimation();

	/* 存世界：把 bOpened 落盘。箱子和存档点走的是同一个 SaveWorldState，
	 * 靠 IMy_SaveInterface 被筛出来 */
	if (AMyGameModeBase* MyGameMode = Cast<AMyGameModeBase>(UGameplayStatics::GetGameMode(this)))
	{
		MyGameMode->SaveWorldState(GetWorld());
	}
}

void AMy_Chest::Multicast_PlayLidAnimation_Implementation()
{
	/* 开箱瞬间清描边：鼠标可能还停在箱子上，而控制器在「目标没变」时会早退，
	 * 不会重新调 HighlightActor，描边就会一直挂着。
	 * 放 Multicast 里是因为它在服务器和所有客户端都执行 */
	UnHighlightActor();

	if (!LidCurve)
	{
		/* 蓝图忘了配曲线：退化成直接到位，至少状态是对的、看得出区别 */
		SetLidInstant();
		return;
	}

	LidTimeline->PlayFromStart();
}

void AMy_Chest::OnRep_bOpened()
{
	/* BeginPlay 之前收到初始复制：什么都不做。
	 * 此时 LidClosedRotation 还是 0，SetLidInstant 会算错，而 BeginPlay 随后
	 * 会把转错后的角度记成「关盖基准」—— 表现就是开一次 90°，读档后变 180°。
	 * BeginPlay 末尾自己会调一次 SetLidInstant，状态不会丢 */
	if (!bVisualInitialized) return;

	/* 关箱（目前没有这个玩法）：没有对应的 RPC，只能自己摆 */
	if (!bOpened)
	{
		SetLidInstant();
		return;
	}

	/* 开箱有两种来源，靠时间窗区分：
	 *
	 * 1. 进关卡时的初始复制（读档 / 中途加入）—— 这时没有 Multicast，
	 *    必须自己摆终态。它一定落在 BeginPlay 之后极短时间内。
	 *
	 * 2. 游戏内开箱 —— 属性复制和 RPC 走同一个 ActorChannel，属性先写、RPC 后写，
	 *    所以这里一定比 Multicast 先执行。如果在这里摆终态，SetLidInstant 里的
	 *    Timeline->Stop() 会把随后播出的动画直接掐掉 —— 表现就是「没有动画弹开」。
	 *    这种交给 Multicast，这里不动。 */
	if (GetWorld()->GetTimeSeconds() - BeginPlayTime < 1.f)
	{
		SetLidInstant();
	}
}

bool AMy_Chest::ShouldLoadTransform_Implementation()
{
	/* 箱子位置不变，返回 true 只会多一次 SetActorTransform */
	return false;
}

// Chest：表现依赖 bReached + LidClosedRotation
void AMy_Chest::LoadActor_Implementation()
{
	/* bOpened 已经在 LoadWorldState 的 Serialize 那步反序列化回来了，
	 * LidClosedRotation 又在 PostInitializeComponents 记好了（早于 Possess），
	 * 所以这里可以直接摆姿势，不播动画 */
	SetLidInstant();
}

void AMy_Chest::HandleLidProgress(float Alpha)
{
	LidMesh->SetRelativeRotation(GetLidRotationAt(Alpha));
}


void AMy_Chest::SetLidInstant()
{
	LidTimeline->Stop();
	LidMesh->SetRelativeRotation(GetLidRotationAt(bOpened ? 1.f : 0.f));
}

FRotator AMy_Chest::GetLidRotationAt(float Alpha) const
{
	/* 在关盖朝向的【局部空间】里再转 LidOpenRotation，也就是绕盖子自己的轴翻。
	 * 不用 LidClosedRotation + LidOpenRotation：欧拉角直接相加是三个分量各自相加，
	 * LidClosedRotation 不为零时合成出来的轴向就歪了 —— 表现就是盖子往左右歪而不是往上翻 */
	const FQuat ClosedQuat = LidClosedRotation.Quaternion();
	const FQuat OpenQuat = ClosedQuat * LidOpenRotation.Quaternion();
	return FQuat::Slerp(ClosedQuat, OpenQuat, Alpha).Rotator();
}

void AMy_Chest::HighlightActor()
{
	/* 开过的箱子不再描边 —— 它已经没有可交互的内容了 */
	if (!bOpened)
	{
		/* 箱体和盖子是两个组件，自定义深度要各开各的 */
		ChestMesh->SetRenderCustomDepth(true);
		LidMesh->SetRenderCustomDepth(true);
	}
}

void AMy_Chest::UnHighlightActor()
{
	ChestMesh->SetRenderCustomDepth(false);
	LidMesh->SetRenderCustomDepth(false);
}

void AMy_Chest::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AMy_Chest, bOpened);
}
