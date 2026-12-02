// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "Aura/Aura.h"
#include "GameFramework/PlayerStart.h"
#include "My_CheckPoint.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UMaterialInstanceDynamic;

/**
 * 存档点（篝火 / 神像）
 * 玩家走进 Sphere 就把自己的 PlayerStartTag 写进存档，死亡重生时 ChoosePlayerStart 靠它挑出生点
 * 之所以继承 APlayerStart：这样它本身就是合法的出生点，不用再另外摆一个 PlayerStart 跟它对位
 */
UCLASS()
class AURA_API AMy_CheckPoint : public APlayerStart
{
	GENERATED_BODY()

public:
	AMy_CheckPoint(const FObjectInitializer& ObjectInitializer);

	/* 已点亮标记。蓝图里可读它决定初始材质，SaveGame 让它能被世界状态序列化带走 */
	UPROPERTY(BlueprintReadWrite, SaveGame)
	bool bReached = false;

	/* 关掉后不会自动绑重叠事件，留给蓝图自己决定什么时候触发（比如先播个开门动画） */
	UPROPERTY(EditAnywhere, Category="Checkpoint")
	bool bBindOverlapCallback = true;

	/* 点亮表现：关掉 Sphere 的碰撞、换成动态材质，真正的发光效果在蓝图事件里做 */
	UFUNCTION(BlueprintCallable)
	void HandleGlowEffects();

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	virtual void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	                             UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
	                             const FHitResult& SweepResult);

	/* 蓝图里接材质发光 / 音效 / 粒子 */
	UFUNCTION(BlueprintImplementableEvent)
	void CheckpointReached(UMaterialInstanceDynamic* DynamicMaterialInstance);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Checkpoint")
	TObjectPtr<UStaticMeshComponent> CheckpointMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Checkpoint")
	TObjectPtr<USphereComponent> Sphere;

	/* 描边用的自定义深度模板值，材质里开了 Custom Depth Stencil 才看得见 */
	UPROPERTY(EditDefaultsOnly, Category="Checkpoint")
	int32 CustomDepthStencilOverride = CUSTOM_DEPTH_TAN;
};
