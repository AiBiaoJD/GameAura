// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "Aura/Aura.h"
#include "GameFramework/PlayerStart.h"
#include "My_Interraction/My_HighlightInterface.h"
#include "My_Interraction/My_SaveInterface.h"
#include "My_CheckPoint.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UMaterialInstanceDynamic;
class UArrowComponent;

/**
 * 存档点（篝火 / 神像）
 * 玩家走进 Sphere 就把自己的 PlayerStartTag 写进存档，死亡重生时 ChoosePlayerStart 靠它挑出生点
 * 之所以继承 APlayerStart：这样它本身就是合法的出生点，不用再另外摆一个 PlayerStart 跟它对位
 */
UCLASS()
class AURA_API AMy_CheckPoint : public APlayerStart, public IMy_SaveInterface, public IMy_HighlightInterface
{
	GENERATED_BODY()

public:
	AMy_CheckPoint(const FObjectInitializer& ObjectInitializer);

	/* 已点亮标记。蓝图里可读它决定初始材质，SaveGame 让它能被世界状态序列化带走
	 * 复制是因为世界数据只存在服务器上：读档时服务器点亮了，客户端那边还是 false，
	 * 没有这条通路客户端永远不亮（跟被动特效那个 bug 同一类） */
	UPROPERTY(BlueprintReadWrite, SaveGame, ReplicatedUsing = OnRep_bReached)
	bool bReached = false;

	/* 关掉后不会自动绑重叠事件，留给蓝图自己决定什么时候触发（比如先播个开门动画） */
	UPROPERTY(EditAnywhere, Category="My_Checkpoint")
	bool bBindOverlapCallback = true;

	/* 点亮表现：关掉 Sphere 的碰撞、换成动态材质，真正的发光效果在蓝图事件里做 */
	UFUNCTION(BlueprintCallable)
	void HandleGlowEffects();

protected:
	virtual void BeginPlay() override;

	/* ===== IMy_SaveInterface ===== */

	/* 存档点本身就是出生点，位置要恢复 */
	virtual bool ShouldLoadTransform_Implementation() override;

	/* 反序列化之后调用：此时 bReached 已经读回来了，按它点亮自己 */
	virtual void LoadActor_Implementation() override;

	/* ===== IMy_HighlightInterface ===== */

	/* 未点亮才描边：点亮的存档点已经没有可交互的内容了 */
	virtual void HighlightActor() override;
	virtual void UnHighlightActor() override;

	/* 点我时人站哪：返回箭头的位置。箭头在蓝图里摆，摆到想让人站的地方 */
	virtual bool GetMoveToLocation(FVector& OutLocation) override;

	/* 客户端收到 bReached=true 时点亮。读档时服务器把 true 复制过来，走的是这条路 */
	UFUNCTION()
	void OnRep_bReached();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	virtual void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	                             UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
	                             const FHitResult& SweepResult);

	/* 蓝图里接材质发光 / 音效 / 粒子 */
	UFUNCTION(BlueprintImplementableEvent)
	void CheckpointReached(UMaterialInstanceDynamic* DynamicMaterialInstance);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="My_Checkpoint")
	TObjectPtr<UStaticMeshComponent> CheckpointMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="My_Checkpoint")
	TObjectPtr<USphereComponent> Sphere;

	/* 点击后人物自动走到这里。蓝图里把它挪到存档点前面，别和 CheckpointMesh 重叠 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="My_Checkpoint")
	TObjectPtr<UArrowComponent> MoveToComponent;

	/* 描边用的自定义深度模板值，材质里开了 Custom Depth Stencil 才看得见 */
	UPROPERTY(EditDefaultsOnly, Category="My_Checkpoint")
	int32 CustomDepthStencilOverride = CUSTOM_DEPTH_TAN;
};
