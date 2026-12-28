// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "My_AnimNotifyState_ParryWindow.generated.h"

/*
 * 完美格挡窗口（AnimNotifyState）
 *
 * 挂在格挡蒙太奇上：NotifyBegin 挂 My_State.ParryWindow，NotifyEnd 摘掉。
 * 窗口跟着蒙太奇时间轴走，PlayRate 改了会按比例缩放，不用手算延迟。
 * 注意：AnimNotifyState 对象是 const 且多角色共享，不能往成员里存状态。
 */
UCLASS(meta = (DisplayName = "My Parry Window"))
class AURA_API UMy_AnimNotifyState_ParryWindow : public UAnimNotifyState
{
	GENERATED_BODY()

public:
	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
	virtual FString GetNotifyName_Implementation() const override;
};
