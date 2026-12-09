// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "My_HighlightInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UMy_HighlightInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 可高亮物体：鼠标指上去要不要描边
 * 和 IMy_Enemy_Interface 分开，是因为「能不能高亮」和「能不能被技能锁定」是两码事 ——
 * 传送门要描边，但它不是攻击目标，光标也不该被隐藏
 */
class AURA_API IMy_HighlightInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	/* 纯虚，不走反射：调用是普通虚函数，比 BlueprintNativeEvent 快，也不需要 .cpp 实现 */
	virtual void HighlightActor() = 0;
	virtual void UnHighlightActor() = 0;
};
