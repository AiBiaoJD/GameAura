// Copyright ABiao


#include "Aura/Public/My_AbilitySystem/Ability/My_AuraSummonAbility.h"

#include "Components/CapsuleComponent.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"

TArray<FVector> UMy_AuraSummonAbility::GetSpawnLocations()
{
	const AActor* Avatar = GetAvatarActorFromActorInfo();
	if (Avatar == nullptr) return TArray<FVector>();

	const FVector Forward = Avatar->GetActorForwardVector();
	const FVector Location = Avatar->GetActorLocation();

	const FVector RightBoundary = Forward.RotateAngleAxis(SpawnSpread / 2.f, FVector::UpVector);
	const FVector LeftBoundary = Forward.RotateAngleAxis(-SpawnSpread / 2.f, FVector::UpVector);

	/* 射线没打到地面时的兜底高度：施法者脚底 */
	float FallbackGroundZ = Location.Z;
	if (const ACharacter* AvatarChar = Cast<ACharacter>(Avatar))
	{
		if (const UCapsuleComponent* Capsule = AvatarChar->GetCapsuleComponent())
		{
			FallbackGroundZ = Location.Z - Capsule->GetScaledCapsuleHalfHeight();
		}
	}

	/* 只打静态物体：ECC_Visibility 会打到玩家/其它召唤物，生成点落在角色身上会让 SpawnActor 碰撞失败返回空 */
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(SummonGround), false, Avatar);

	TArray<FVector> SpawnLocations;
	SpawnLocations.Reserve(NumMinions);

	for (int32 i = 0; i < NumMinions; i++)
	{
		FVector Direction;
		if (NumMinions == 1)
		{
			Direction = Forward;
		}
		else
		{
			const float Alpha = (float)i / (float)(NumMinions - 1);
			Direction = FMath::Lerp(LeftBoundary, RightBoundary, Alpha).GetSafeNormal();
		}

		const float RandomDistance = FMath::FRandRange(MinSpawnDistance, MaxSpawnDistance);
		const FVector HorizontalLocation = Location + Direction * RandomDistance;

		const FVector Start = HorizontalLocation + FVector(0.f, 0.f, 800.f);
		const FVector End   = HorizontalLocation - FVector(0.f, 0.f, 800.f);

		FHitResult Hit;
		FVector GroundLocation = HorizontalLocation;
		GroundLocation.Z = FallbackGroundZ;
		if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_WorldStatic, QueryParams))
		{
			GroundLocation = Hit.Location;
		}

		SpawnLocations.Add(GroundLocation);
	}

	return SpawnLocations;
}

TSubclassOf<APawn> UMy_AuraSummonAbility::GetRandomMinionClass()
{
    if (MinionClasses.Num() == 0)
    {
        return nullptr;
    }
    const int32 Selection = FMath::RandRange(0, MinionClasses.Num() - 1);
    return MinionClasses[Selection];
}
