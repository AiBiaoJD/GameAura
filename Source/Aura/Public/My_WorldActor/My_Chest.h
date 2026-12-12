// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "My_Interraction/My_SaveInterface.h"
#include "My_Interraction/My_HighlightInterface.h"
#include "My_Chest.generated.h"

class UStaticMeshComponent;
class USphereComponent;
class UTimelineComponent;
class UCurveFloat;

/**
 * 宝箱：世界存档的第二类消费者
 * 和存档点同构 —— 存的是一个 SaveGame 的 bool，不是盖子的角度。
 * 角度由 bOpened 推导，存了反而会带来复制不同步和读档播动画的麻烦
 */
UCLASS()
class AURA_API AMy_Chest : public AActor, public IMy_SaveInterface, public IMy_HighlightInterface
{
	GENERATED_BODY()

public:
	AMy_Chest();

	/* ===== IMy_SaveInterface ===== */
	/* 箱子位置不会变，没有 transform 要恢复 */
	virtual bool ShouldLoadTransform_Implementation() override;
	virtual void LoadActor_Implementation() override;

	/* ===== IMy_HighlightInterface ===== */
	virtual void HighlightActor() override;
	virtual void UnHighlightActor() override;

protected:
	virtual void BeginPlay() override;

	/* 组件初始化完、蓝图里的 Transform 覆盖也应用了，但还没到 Login / Possess。
	 * 在这里记下关盖朝向，保证 LoadActor 被调用时基准已经就绪 */
	virtual void PostInitializeComponents() override;

	/* 根组件。必须标 UPROPERTY 并且存成成员 ——
	 * 用局部变量创建的话，蓝图里选中它会是个空白的 Details 面板，
	 * 连 Transform 都改不了（缩放不了就是这个原因） */
	UPROPERTY(VisibleAnywhere, Category="My_Chest")
	TObjectPtr<USceneComponent> RootScene;

	UPROPERTY(VisibleAnywhere, Category="My_Chest")
	TObjectPtr<UStaticMeshComponent> ChestMesh;

	/* 顶盖。素材的 pivot 在铰链处，所以直接转它，不需要额外的铰链组件 */
	UPROPERTY(VisibleAnywhere, Category="My_Chest")
	TObjectPtr<UStaticMeshComponent> LidMesh;

	UPROPERTY(VisibleAnywhere, Category="My_Chest")
	TObjectPtr<USphereComponent> Sphere;

	UPROPERTY(VisibleAnywhere, Category="My_Chest")
	TObjectPtr<UTimelineComponent> LidTimeline;

	/* 蓝图里建 CurveFloat：0 秒 → 0，0.45 秒 → 1 */
	UPROPERTY(EditAnywhere, Category="My_Chest")
	TObjectPtr<UCurveFloat> LidCurve;

	/* 开盖的【增量】角度，会加在盖子初始朝向上。
	 * 注意 FRotator 的构造顺序是 (Pitch, Yaw, Roll)，分别绕 Y / Z / X 轴 ——
	 * 盖子上翻是绕【左右方向的轴】转，也就是绕 X，对应第三个分量 Roll。
	 * 填第一个分量（Pitch）会变成绕 Y 转，表现是盖子左右翻，不是往上开 */
	UPROPERTY(EditAnywhere, Category="My_Chest")
	FRotator LidOpenRotation = FRotator(0.f, 0.f, 90.f);

	/* 开没开。存的是这个 bool，盖子的角度是它的表现。
	 * 加 Category 是为了在细节面板里能直接看到当前状态（调试用） */
	UPROPERTY(VisibleInstanceOnly, Category="My_Chest", SaveGame, ReplicatedUsing = OnRep_bOpened)
	bool bOpened = false;

	UFUNCTION()
	void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	                     UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
	                     const FHitResult& SweepResult);

	UFUNCTION()
	void OnRep_bOpened();

	/* 播开盖动画。用 Reliable：丢了就永远不播（OnRep 只摆终态，不补播） */
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlayLidAnimation();

	UFUNCTION()
	void HandleLidProgress(float Alpha);

	/* 不播动画，直接把盖子摆到当前状态对应的位置 */
	void SetLidInstant();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:
	/* 盖子的关盖朝向。BeginPlay 时记下来 ——
	 * 素材的 top 组件在蓝图里可能本身带旋转，不能假设它是 0 */
	FRotator LidClosedRotation = FRotator::ZeroRotator;

	/* BeginPlay 的时刻，用来区分「进关卡时的初始复制」和「游戏内开箱」。
	 * 两者都会走 OnRep_bOpened，但只有前者需要自己摆终态 */
	float BeginPlayTime = 0.f;

	/* 表现层是否已经初始化完。
	 * 客户端可能在 BeginPlay 之前就收到 bOpened=true 的初始复制并触发 OnRep，
	 * 那时 LidClosedRotation 还没赋值，SetLidInstant 会把盖子先转到一个错误角度，
	 * 接着 BeginPlay 又把那个错误角度当成「关盖基准」—— 开一次 90，读档变 180 */
	bool bVisualInitialized = false;

	/* 按 Alpha 算盖子该在的角度。
	 * 用四元数在关盖朝向的局部空间里复合，不用 FRotator 相加 ——
	 * 欧拉角直接相加在 LidClosedRotation 非零时会转错轴（表现为左右歪而不是上下翻） */
	FRotator GetLidRotationAt(float Alpha) const;
};
