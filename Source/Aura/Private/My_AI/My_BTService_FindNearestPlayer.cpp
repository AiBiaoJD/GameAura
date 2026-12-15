// Copyright ABiao


#include "My_AI/My_BTService_FindNearestPlayer.h"
#include "AIController.h"
#include "BehaviorTree/BTFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "My_Interraction/My_CombatInterface.h"

void UMy_BTService_FindNearestPlayer::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	APawn* OwningPawn = AIOwner ? AIOwner->GetPawn() : nullptr;

	const FName TargetTag = OwningPawn->ActorHasTag(FName("Player")) ? FName("Enemy") : FName("Player");

	TArray<AActor*> ActorWithTag;
	UGameplayStatics::GetAllActorsWithTag(OwningPawn, TargetTag, ActorWithTag);

	float ClosestDistance = TNumericLimits<float>::Max();
	AActor* ClosestActor = nullptr;
	for (AActor* Actor : ActorWithTag)
	{
		if (IsValid(Actor) && IsValid(OwningPawn))
		{
			/* 跳过尸体：死亡到重生之间 Pawn 还在关卡里、标签也没摘，
			 * 不过滤的话敌人会一直把它当目标继续平 A */
			if (Actor->Implements<UMy_CombatInterface>() && IMy_CombatInterface::Execute_IsDead(Actor)) continue;

			const float Distance = OwningPawn->GetDistanceTo(Actor);
			if (Distance < ClosestDistance && Distance <= SearchRadius)
			{
				ClosestDistance = Distance;
				ClosestActor = Actor;
			}
		}
	}
	UBTFunctionLibrary::SetBlackboardValueAsObject(this, TargetToFollowSelector,ClosestActor);
	UBTFunctionLibrary::SetBlackboardValueAsFloat(this, DistanceToTargetSelector,ClosestDistance);
}
