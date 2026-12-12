// Copyright ABiao


#include "My_CheckPoint/My_Entrance.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "My_GameMode/MyGameModeBase.h"
#include "My_Interraction/My_PlayerInterface.h"

AMy_Entrance::AMy_Entrance(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	/* 没有门框，CheckpointMesh 本身就是那个洞。
	 * 父类把它当实体（QueryAndPhysics + Block 全部），玩家会撞在空气墙上，
	 * 这里改成「挡射线、不挡人」—— 挡射线是为了让 CursorTrace 能打中它，
	 * 否则鼠标指上去射线直接穿过去，这个 Actor 永远不高亮 */
	CheckpointMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CheckpointMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	CheckpointMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	/* 半透明的面投影会在洞里压一块黑影 */
	CheckpointMesh->SetCastShadow(false);
}

void AMy_Entrance::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                   UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
                                   const FHitResult& SweepResult)
{
	/* 只认玩家：敌人踩进来不该触发切图 */
	if (!IsValid(OtherActor) || !OtherActor->Implements<UMy_PlayerInterface>()) return;

	/* 切图只能服务器发起：客户端自己 OpenLevel 会脱队，连不回主机 */
	if (!HasAuthority()) return;

	/* 没配目的地就直接退出：否则会拿空资产名去写书签，把存档写坏 */
	if (DestinationMap.IsNull())
	{
		UE_LOG(LogTemp, Warning, TEXT("[My_Entrance] %s 没设置 DestinationMap，忽略这次触发"), *GetName());
		return;
	}

	/* 方案 A：走之前就把书签改成目的地。
	 * 第二个参数是目的地的【资产名】（如 "DunGeon"），不是显示名 ——
	 * SaveWorldState 里拿它同时改 MapAssetName 和 MapName */
	if (AMyGameModeBase* MyGameMode = Cast<AMyGameModeBase>(UGameplayStatics::GetGameMode(this)))
	{
		MyGameMode->SaveWorldState(GetWorld(), DestinationMap.ToSoftObjectPath().GetAssetName());
	}

	/* 目的地出生点：到了对面，ChoosePlayerStart 靠这个标记挑点 */
	IMy_PlayerInterface::Execute_SaveProgress(OtherActor, DestinationPlayerStartTag);

	/* 这里不能调 HandleGlowEffects：它会把 Sphere 关掉，门就只能走一次 */

	/* 单机和联机切图是两套逻辑。
	 * OpenLevelBySoftObjectPtr 的 bAbsolute 默认 true，Listen Server 上它内部走
	 * ServerTravel，发给客户端的是「不带 Host:Port 的裸路径」—— 客户端收到后
	 * 无处可连，直接掉回主菜单。联机必须 ServerTravel(?listen) +
	 * 客户端 TRAVEL_Relative 保留当前连接 */
	UWorld* World = GetWorld();
	if (World == nullptr) return;

	const ENetMode NetMode = World->GetNetMode();
	if (NetMode != NM_ListenServer && NetMode != NM_DedicatedServer)
	{
		UGameplayStatics::OpenLevelBySoftObjectPtr(this, DestinationMap, true);
		return;
	}

	/* 先把路径取出来：ServerTravel 会销毁当前 World，之后 this 就不能用了 */
	const FString MapPath = DestinationMap.GetLongPackageName();

	/* 客户端必须收到「带主机地址」的目标，否则它不知道该连哪。
	 * TRAVEL_Relative 会保留当前连接的 127.0.0.1:17777，只换地图名 */
	for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
	{
		if (APlayerController* PC = It->Get())
		{
			// 只处理远程玩家，主机自己不需要
			if (PC->GetNetConnection() != nullptr)
			{
				PC->ClientTravel(MapPath, TRAVEL_Relative);
			}
		}
	}

	/* bAbsolute 必须是 false：ServerTravel 内部发给客户端的 NextURL 才带得上地址 */
	World->ServerTravel(MapPath + TEXT("?listen"), false);
}

void AMy_Entrance::HighlightActor()
{
	/* 无条件描边：传送门的 bReached 只是「走过一次」，不是「用完了」 */
	CheckpointMesh->SetRenderCustomDepth(true);
}

void AMy_Entrance::LoadActor_Implementation()
{
	/* 传送门没有「已点亮」状态，读档时什么都不做 */
}
