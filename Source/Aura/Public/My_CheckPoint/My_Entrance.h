// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "My_CheckPoint/My_CheckPoint.h"
#include "My_Entrance.generated.h"

class UWorld;

/**
 * 传送门
 * 和存档点的区别：踩上去不是记下位置，是换图
 * 换图前先把书签改成目的地，这样在对面死了能在对面重生，而不是被踢回旧图
 */
UCLASS()
class AURA_API AMy_Entrance : public AMy_CheckPoint
{
	GENERATED_BODY()

public:
	AMy_Entrance(const FObjectInitializer& ObjectInitializer);

	/* 目的地关卡资产。蓝图里选资产，不是填名字 */
	UPROPERTY(EditAnywhere, Category="My_Entrance")
	TSoftObjectPtr<UWorld> DestinationMap;

	/* 到对面站哪个出生点：填对面存档点 / PlayerStart 的 PlayerStartTag */
	UPROPERTY(EditAnywhere, Category="My_Entrance")
	FName DestinationPlayerStartTag;

protected:
	/* 这里不能加 UFUNCTION：父类已经是 UFUNCTION，子类重复标注 UHT 会报错。
	 * 父类 BeginPlay 里 AddDynamic 绑的是基类那个，调用时走虚函数表，会进到这里 */
	virtual void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	                             UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
	                             const FHitResult& SweepResult) override;

	/* 传送门没有「用完了」的概念：父类的 if (!bReached) 会让它走过一次后永远不亮 */
	virtual void HighlightActor() override;

	/* 父类会因为 bReached 去点亮换材质，传送门不需要这个表现 */
	virtual void LoadActor_Implementation() override;
};
