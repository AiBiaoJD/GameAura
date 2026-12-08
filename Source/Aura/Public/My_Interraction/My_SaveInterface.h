// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "My_SaveInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UMy_SaveInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 世界存档的筛选接口
 * 实现它的 Actor 才会被 SaveWorldState 存下来
 * 不实现的一律跳过 —— 不筛的话 ActorIterator 会把特效、子弹、掉落物全存进去，存档直接爆
 */
class AURA_API IMy_SaveInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	/* 读档时要不要恢复这个 Actor 的位置
	 * 返回 false 的典型：位置跟着别人走的（挂在角色身上的、由父 Actor 摆布的） */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	bool ShouldLoadTransform();

	/* 读档后的后处理。此时变量已经反序列化完，这里只做表现层的事
	 * 例：Checkpoint 读到 bReached=true，在这里点亮自己 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void LoadActor();
};
