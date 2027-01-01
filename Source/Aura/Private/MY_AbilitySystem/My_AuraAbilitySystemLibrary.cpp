// Copyright ABiao


#include "Aura/Public/My_AbilitySystem/My_AuraAbilitySystemLibrary.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "My_AuraAbilityTypes.h"
#include "Kismet/GameplayStatics.h"
#include "My_Controler/My_AuraPlayerState.h"
#include "Aura/Public/My_GameMode/MyGameModeBase.h"
#include "My_GameMode/My_GameState.h"
#include "My_Interraction/My_CombatInterface.h"
#include "My_UI/HUD/My_AuraHUD.h"
#include "Engine/Engine.h"          // GEngine / EGetWorldErrorMode


bool UMy_AuraAbilitySystemLibrary::MakeWidgetControllerParams(const UObject* WorldContextObject, FMY_WidgetControllerParams& Params, AMy_AuraHUD*& HUD)
{
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(WorldContextObject, 0))
	{
		HUD = Cast<AMy_AuraHUD>(PC->GetHUD());
		if (HUD)
		{
			AMy_AuraPlayerState* PS = PC->GetPlayerState<AMy_AuraPlayerState>();
			UAbilitySystemComponent* ASC = PS->GetAbilitySystemComponent();
			UAttributeSet* AS = PS->GetAttributeSet();

			Params.AttributeSet = AS;
			Params.PlayerController = PC;
			Params.PlayerState = PS;
			Params.AbilitySystemComponent = ASC;
			return true;
		}
	}
	return false;
}

UMy_OverlayWidgetController* UMy_AuraAbilitySystemLibrary::My_GetOverlayWidgetController(const UObject* WorldContextObject)
{
	FMY_WidgetControllerParams Params;
	AMy_AuraHUD* HUD = nullptr;
	if (MakeWidgetControllerParams(WorldContextObject, Params, HUD))
	{
		return HUD->GetOverlayWidgetController(Params);
	}
	return nullptr;
}

UMy_AttributeMenuWidgetController* UMy_AuraAbilitySystemLibrary::My_GetAttributeMenuWidgetController(const UObject* WorldContextObject)
{
	FMY_WidgetControllerParams Params;
	AMy_AuraHUD* HUD = nullptr;
	if (MakeWidgetControllerParams(WorldContextObject, Params, HUD))
	{
		return HUD->GetAttributeMenuWidgetController(Params);
	}
	return nullptr;
}

UMy_SpellMenuWidgetController* UMy_AuraAbilitySystemLibrary::My_GetSpellMenuWidgetController(const UObject* WorldContextObject)
{
	FMY_WidgetControllerParams Params;
	AMy_AuraHUD* HUD = nullptr;
	if (MakeWidgetControllerParams(WorldContextObject, Params, HUD))
	{
		return HUD->GetSpellMenuWidgetController(Params);
	}
	return nullptr;
}

void UMy_AuraAbilitySystemLibrary::GiveDefaultAttributes(const UObject* WorldContextObject,
                                                         EMy_CharacterClass CharacterType, float level,
                                                         UAbilitySystemComponent* ASC)
{
	UMy_CharacterClassInfo* ClassInfo = GetCharacterClassInfo(WorldContextObject);
	FMy_CharacterClassDefaultInfo ClassDefaultInfo = ClassInfo->GetClassDefaultInfo(CharacterType);

	FGameplayEffectContextHandle ContextHandle = ASC->MakeEffectContext();
	ContextHandle.AddSourceObject(ASC->GetAvatarActor());

	const FGameplayEffectSpecHandle PrimatySpecHandle = ASC->MakeOutgoingSpec(
		ClassDefaultInfo.PrimaryAttributes, level, ContextHandle);
	ASC->ApplyGameplayEffectSpecToSelf(*PrimatySpecHandle.Data.Get());

	const FGameplayEffectSpecHandle SecondarySpecHandle = ASC->MakeOutgoingSpec(
		ClassInfo->SecondaryAttributes, level, ContextHandle);
	ASC->ApplyGameplayEffectSpecToSelf(*SecondarySpecHandle.Data.Get());

	const FGameplayEffectSpecHandle VitalSpecHandle = ASC->MakeOutgoingSpec(
		ClassInfo->VitalAttributes, level, ContextHandle);
	ASC->ApplyGameplayEffectSpecToSelf(*VitalSpecHandle.Data.Get());
}

void UMy_AuraAbilitySystemLibrary::GiveStartupAbilities(const UObject* WorldContextObject, UAbilitySystemComponent* ASC, EMy_CharacterClass CharacterType)
{
	UMy_CharacterClassInfo* ClassInfo = GetCharacterClassInfo(WorldContextObject);
	if (ClassInfo == nullptr) return;

	//共有能力
	for (auto Ability : ClassInfo->CommonAbility)
	{
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(Ability, 1);
		ASC->GiveAbility(AbilitySpec);
	}

	//特定能力
	const FMy_CharacterClassDefaultInfo& DefaultInfo = ClassInfo->GetClassDefaultInfo(CharacterType);
	for (TSubclassOf<UGameplayAbility> AbilityClass : DefaultInfo.StartupAbilities)
	{
		if (ASC->GetAvatarActor()->Implements<UMy_CombatInterface>())
		{
			/*
			 * 技能等级要夹到 31 以内，不能直接用角色等级。
			 *
			 * 技能激活时 MakeEffectContext 会调 SetAbility，把 GetAbilityLevel() 写进
			 * FGameplayEffectContext::AbilityLevel（GameplayEffectTypes.cpp:180）；
			 * 这个值随后会进 GameplayCue 参数，而引擎给 Cue 里的等级只留了 5 bit
			 * （GameplayEffectTypes.cpp:944 NUM_LEVEL_BITS = 5，MAX_LEVEL = 31），
			 * 超过就在 FGameplayCueParameters::NetSerialize 里触发 ensureMsgf 断言
			 * （:1066 GameplayEffectLevel / :1076 AbilityLevel）。
			 *
			 * 夹住不影响角色强度：属性走的是 GiveDefaultAttributes 那条路，仍用真实等级取曲线。
			 */
			const int32 AbilityLevel = FMath::Clamp(IMy_CombatInterface::Execute_GetPlayerLevel(ASC->GetAvatarActor()), 1, 31);
			FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass, AbilityLevel);
			ASC->GiveAbility(AbilitySpec);
		}
	}
}

int32 UMy_AuraAbilitySystemLibrary::GetXPRewardForClassAndLevel(const UObject* WorldContextObject, EMy_CharacterClass CharacterType, int32 level)
{
	UMy_CharacterClassInfo* ClassInfo = GetCharacterClassInfo(WorldContextObject);
	if (ClassInfo == nullptr) return 0;
	FMy_CharacterClassDefaultInfo ClassDefaultInfo = ClassInfo->GetClassDefaultInfo(CharacterType);
	float Xp = ClassDefaultInfo.XPReward.GetValueAtLevel(level);
	return static_cast<int32>(Xp);
}

FGameplayEffectContextHandle UMy_AuraAbilitySystemLibrary::ApplyDamageEffect(const FMy_DamageEffectParams& Params)
{
	// 两个 ASC 任一为空就直接返回：再往下走会在空指针上调用 ApplyGameplayEffectSpecToSelf
	if (Params.SourceASC == nullptr || Params.TargetASC == nullptr)
	{
		return FGameplayEffectContextHandle();
	}

	const AActor* SourceAvatarActor = Params.SourceASC->GetAvatarActor();
	const FMy_AuraGameplayTags GameplayTags = FMy_AuraGameplayTags::GetInstance();

	FGameplayEffectContextHandle EffectContextHandle = Params.SourceASC->MakeEffectContext();
	EffectContextHandle.AddSourceObject(SourceAvatarActor);
	SetDeathImpulse(EffectContextHandle, Params.DeathImpulse);
	SetKnockback(EffectContextHandle, Params.Knockback);
	SetIsRadialDamage(EffectContextHandle, Params.bIsRadialDamage);
	SetRadialDamageInnerRadius(EffectContextHandle, Params.RadialDamageInnerRadius);
	SetRadialDamageOuterRadius(EffectContextHandle, Params.RadialDamageOuterRadius);
	SetRadialDamageOrigin(EffectContextHandle, Params.RadialDamageOrigin);

	FGameplayEffectSpecHandle EffectSpecHandle = Params.SourceASC->MakeOutgoingSpec(Params.DamageGameplayEffectClass, Params.AbilityLevel, EffectContextHandle);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(EffectSpecHandle, Params.DamageType, Params.BaseDamage);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(EffectSpecHandle, GameplayTags.My_Debuff_Chance, Params.DebuffChance);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(EffectSpecHandle, GameplayTags.My_Debuff_Damage, Params.DebuffDamage);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(EffectSpecHandle, GameplayTags.My_Debuff_Duration, Params.DebuffDuration);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(EffectSpecHandle, GameplayTags.My_Debuff_Frequency, Params.DebuffFrequency);
	// 削韧（SetByCaller → ExecCalc 写进 Context，HandleIncomingDamage 判 Boss 是否被打断）
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(EffectSpecHandle, GameplayTags.My_EffectData_Poise, Params.PoiseDamage);
	// 危招：挂 DynamicAssetTag，ExecCalc 看到 My_Attack.Unblockable 就跳过格挡判定
	if (Params.bUnblockable && EffectSpecHandle.IsValid() && EffectSpecHandle.Data.IsValid())
	{
		EffectSpecHandle.Data->AddDynamicAssetTag(GameplayTags.My_Attack_Unblockable);
	}
	Params.TargetASC->ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data);

	return EffectContextHandle;
}


UMy_CharacterClassInfo* UMy_AuraAbilitySystemLibrary::GetCharacterClassInfo(const UObject* WorldContextObject)
{
	const AMyGameModeBase* AuraGameMode = Cast<AMyGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (!AuraGameMode) return nullptr;
	return AuraGameMode->CharacterClassInfo;
}

UMy_AbilityInfo* UMy_AuraAbilitySystemLibrary::GetAbilityInfo(const UObject* WorldContextObject)
{
	const AMyGameModeBase* AuraGameMode = Cast<AMyGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (!AuraGameMode) return nullptr;
	return AuraGameMode->AbilityInfo;
}

bool UMy_AuraAbilitySystemLibrary::IsBlockedHit(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<const FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		return AuraGamePlayEffectContext->IsBlockedHit();
	}
	return false;
}

bool UMy_AuraAbilitySystemLibrary::IsCriticalHit(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<const FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		return AuraGamePlayEffectContext->IsCriticalHit();
	}
	return false;
}

void UMy_AuraAbilitySystemLibrary::SetIsBlockedHit(FGameplayEffectContextHandle& EffectContextHandle, bool IsBlocked)
{
	if (FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		AuraGamePlayEffectContext->SetIsBlockedHit(IsBlocked);
	}
}

void UMy_AuraAbilitySystemLibrary::SetIsCriticalHit(FGameplayEffectContextHandle& EffectContextHandle, bool IsCritical)
{
	if (FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		AuraGamePlayEffectContext->SetIsCriticalHit(IsCritical);
	}
}

bool UMy_AuraAbilitySystemLibrary::IsSuccessfulDebuff(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<const FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		return AuraGamePlayEffectContext->IsSuccessfulDebuff();
	}
	return false;
}

float UMy_AuraAbilitySystemLibrary::GetDebuffDamage(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<const FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		return AuraGamePlayEffectContext->GetDebuffDamage();
	}
	return 0.f;
}

float UMy_AuraAbilitySystemLibrary::GetDebuffDuration(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<const FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		return AuraGamePlayEffectContext->GetDebuffDuration();
	}
	return 0.f;
}

float UMy_AuraAbilitySystemLibrary::GetDebuffFrequency(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<const FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		return AuraGamePlayEffectContext->GetDebuffFrequency();
	}
	return 0.f;
}

void UMy_AuraAbilitySystemLibrary::SetIsSuccessfulDebuff(FGameplayEffectContextHandle& EffectContextHandle, bool bInSuccessfulDebuff)
{
	if (FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		AuraGamePlayEffectContext->SetIsSuccessfulDebuff(bInSuccessfulDebuff);
	}
}

void UMy_AuraAbilitySystemLibrary::SetDebuffDamage(FGameplayEffectContextHandle& EffectContextHandle, float InDamage)
{
	if (FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		AuraGamePlayEffectContext->SetDebuffDamage(InDamage);
	}
}

void UMy_AuraAbilitySystemLibrary::SetDebuffDuration(FGameplayEffectContextHandle& EffectContextHandle, float InDuration)
{
	if (FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		AuraGamePlayEffectContext->SetDebuffDuration(InDuration);
	}
}

void UMy_AuraAbilitySystemLibrary::SetDebuffFrequency(FGameplayEffectContextHandle& EffectContextHandle, float InFrequency)
{
	if (FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		AuraGamePlayEffectContext->SetDebuffFrequency(InFrequency);
	}
}

FGameplayTag UMy_AuraAbilitySystemLibrary::GetDamageType(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<const FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		return AuraGamePlayEffectContext->GetDamageType();
	}
	return FGameplayTag();
}

FVector UMy_AuraAbilitySystemLibrary::GetDeathImpulse(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<const FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		return AuraGamePlayEffectContext->GetDeathImpulse();
	}
	return FVector::ZeroVector;
}

float UMy_AuraAbilitySystemLibrary::GetPoiseDamage(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<const FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		return AuraGamePlayEffectContext->GetPoiseDamage();
	}
	return 0.f;
}

FVector UMy_AuraAbilitySystemLibrary::GetKnockback(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<const FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		return AuraGamePlayEffectContext->GetKnockback();
	}
	return FVector::ZeroVector;
}

bool UMy_AuraAbilitySystemLibrary::IsRadialDamage(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<const FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		return AuraGamePlayEffectContext->IsRadialDamage();
	}
	return false;
}

float UMy_AuraAbilitySystemLibrary::GetRadialDamageInnerRadius(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<const FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		return AuraGamePlayEffectContext->GetRadialDamageInnerRadius();
	}
	return 0.f;
}

float UMy_AuraAbilitySystemLibrary::GetRadialDamageOuterRadius(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<const FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		return AuraGamePlayEffectContext->GetRadialDamageOuterRadius();
	}
	return 0.f;
}

FVector UMy_AuraAbilitySystemLibrary::GetRadialDamageOrigin(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<const FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		return AuraGamePlayEffectContext->GetRadialDamageOrigin();
	}
	return FVector::ZeroVector;
}

void UMy_AuraAbilitySystemLibrary::SetDamageType(FGameplayEffectContextHandle& EffectContextHandle, const FGameplayTag& InDamageType)
{
	if (FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		AuraGamePlayEffectContext->SetDamageType(InDamageType);
	}
}

void UMy_AuraAbilitySystemLibrary::SetDeathImpulse(FGameplayEffectContextHandle& EffectContextHandle, FVector InDeathImpulse)
{
	if (FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		AuraGamePlayEffectContext->SetDeathImpulse(InDeathImpulse);
	}
}

void UMy_AuraAbilitySystemLibrary::SetPoiseDamage(FGameplayEffectContextHandle& EffectContextHandle, float InPoiseDamage)
{
	if (FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		AuraGamePlayEffectContext->SetPoiseDamage(InPoiseDamage);
	}
}

void UMy_AuraAbilitySystemLibrary::SetKnockback(FGameplayEffectContextHandle& EffectContextHandle, FVector InKnockback)
{
	if (FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		AuraGamePlayEffectContext->SetKnockback(InKnockback);
	}
}

void UMy_AuraAbilitySystemLibrary::SetIsRadialDamage(FGameplayEffectContextHandle& EffectContextHandle, bool bInIsRadialDamage)
{
	if (FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		AuraGamePlayEffectContext->SetIsRadialDamage(bInIsRadialDamage);
	}
}

void UMy_AuraAbilitySystemLibrary::SetRadialDamageInnerRadius(FGameplayEffectContextHandle& EffectContextHandle, float InInnerRadius)
{
	if (FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		AuraGamePlayEffectContext->SetRadialDamageInnerRadius(InInnerRadius);
	}
}

void UMy_AuraAbilitySystemLibrary::SetRadialDamageOuterRadius(FGameplayEffectContextHandle& EffectContextHandle, float InOuterRadius)
{
	if (FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		AuraGamePlayEffectContext->SetRadialDamageOuterRadius(InOuterRadius);
	}
}

void UMy_AuraAbilitySystemLibrary::SetRadialDamageOrigin(FGameplayEffectContextHandle& EffectContextHandle, FVector InOrigin)
{
	if (FMY_AuraGamePlayEffectContext* AuraGamePlayEffectContext = static_cast<FMY_AuraGamePlayEffectContext*>(EffectContextHandle.Get()))
	{
		AuraGamePlayEffectContext->SetRadialDamageOrigin(InOrigin);
	}
}

void UMy_AuraAbilitySystemLibrary::GetLivePlayersWithRadius(const UObject* WorldContextObject, TArray<AActor*>& OutOverLappingActors, const TArray<AActor*>& ActorToIgnore, float Radius, const FVector& SphereOrigin)
{
	FCollisionQueryParams SphereParams;
	SphereParams.AddIgnoredActors(ActorToIgnore);

	TArray<FOverlapResult> Overlaps;
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		World->OverlapMultiByObjectType(Overlaps, SphereOrigin, FQuat::Identity, FCollisionObjectQueryParams(FCollisionObjectQueryParams::InitType::AllDynamicObjects), FCollisionShape::MakeSphere(Radius), SphereParams);
		for (FOverlapResult& Overlap : Overlaps)
		{
			if (Overlap.GetActor()->Implements<UMy_CombatInterface>() && !IMy_CombatInterface::Execute_IsDead(Overlap.GetActor()))
			{
				AActor* Avatar = IMy_CombatInterface::Execute_GetAvatar(Overlap.GetActor());
				// 关键：添加去重检查
				if (Avatar && !OutOverLappingActors.Contains(Avatar))
				{
					OutOverLappingActors.Add(Avatar);
				}
			}
		}
	}
}

void UMy_AuraAbilitySystemLibrary::GetClosestTargets(int32 MaxTargetNum, const TArray<AActor*>& OverlapActors, TArray<AActor*>& OutClosestTargets, const FVector& Origin)
{
	// 统一成「覆盖」语义：先清空，避免调用者带进来的旧内容影响结果
	OutClosestTargets.Reset();

	if (MaxTargetNum <= 0 || OverlapActors.Num() == 0)
	{
		return;
	}

	// 数量本来就够，不需要筛选
	if (OverlapActors.Num() <= MaxTargetNum)
	{
		OutClosestTargets = OverlapActors;
		return;
	}

	// ① 每个 Actor 的距离只算一次（用平方距离，只比大小不用开方）
	TArray<TPair<double, AActor*>> Distances;
	Distances.Reserve(OverlapActors.Num());
	for (AActor* Actor : OverlapActors)
	{
		if (!IsValid(Actor)) continue;

		Distances.Emplace((Actor->GetActorLocation() - Origin).SizeSquared(), Actor);
	}

	const int32 NumToTake = FMath::Min(MaxTargetNum, Distances.Num());
	if (NumToTake <= 0)
	{
		return;
	}

	// ② 一次排序 O(n log n)
	Distances.Sort([](const TPair<double, AActor*>& A, const TPair<double, AActor*>& B)
	{
		return A.Key < B.Key;
	});

	// ③ 只取前 k 个
	OutClosestTargets.Reserve(NumToTake);
	for (int32 Index = 0; Index < NumToTake; ++Index)
	{
		OutClosestTargets.Add(Distances[Index].Value);
	}
}

bool UMy_AuraAbilitySystemLibrary::IsNotFriend(AActor* FirstActor, AActor* SecondActor)
{
	const bool BothArePlayer = FirstActor->ActorHasTag("Player") && SecondActor->ActorHasTag("Player");
	const bool BothAreEnemy = FirstActor->ActorHasTag("Enemy") && SecondActor->ActorHasTag("Enemy");
	const bool Friends = BothArePlayer || BothAreEnemy;
	return !Friends;
}

TArray<FRotator> UMy_AuraAbilitySystemLibrary::GetEvenSpreadRotators(const FVector& Forward, const FVector& RotateAxis, float TotalSpreadAngle, int32 Count, bool bClosedLoop)
{
	TArray<FRotator> ResultRots;
	if (Count <= 0) return ResultRots;

	if (Count == 1)
	{
		ResultRots.Add(Forward.Rotation());
		return ResultRots;
	}

	/*
	 * 分母决定首尾间距：
	 * 开环扇形 = Count-1（N 个点之间有 N-1 段）
	 * 闭环整圆 = Count  （绕一圈的 N 段里，最后一段直接接回起点）
	 * 传 360 时若还用 Count-1，首尾的 -180 与 +180 转出来是同一个方向，两颗球会重叠
	 */
	const float Divisor = bClosedLoop ? static_cast<float>(Count) : static_cast<float>(Count - 1);
	const float DeltaAngle = TotalSpreadAngle / Divisor;
	const float StartAngle = -TotalSpreadAngle / 2.f;

	for (int32 i = 0; i < Count; i++)
	{
		// 计算当前这一发相对于Forward的偏移角度
		const float CurrentAngle = StartAngle + DeltaAngle * i;
		// 以Forward为基准，绕Axis轴旋转得到方向
		const FVector Dir = Forward.RotateAngleAxis(CurrentAngle, RotateAxis);
		ResultRots.Add(Dir.Rotation());
	}
	return ResultRots;
}


TArray<FVector> UMy_AuraAbilitySystemLibrary::GetEvenSpreadDirections(const FVector& Forward, const FVector& RotateAxis, float TotalSpreadAngle, int32 Count)
{
	TArray<FVector> ResultDirs;
	if (Count <= 0) return ResultDirs;

	if (Count == 1)
	{
		ResultDirs.Add(Forward);
		return ResultDirs;
	}

	for (int32 i = 0; i < Count; i++)
	{
		// 计算当前这一发相对于Forward的偏移角度
		float CurrentAngle = (-TotalSpreadAngle / 2.f) + (TotalSpreadAngle * (float)i / (Count - 1));
		// 以Forward为基准，绕Axis轴旋转得到方向
		FVector Dir = Forward.RotateAngleAxis(CurrentAngle, RotateAxis);
		ResultDirs.Add(Dir);
	}
	return ResultDirs;
}

/*
 * Loot 掉落
 */
UDataTable* UMy_AuraAbilitySystemLibrary::GetLootTable(const UObject* WorldContextObject)
{
	const AMyGameModeBase* GameMode = Cast<AMyGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	return GameMode ? GameMode->LootTable : nullptr;
}

UDataTable* UMy_AuraAbilitySystemLibrary::GetItemTable(const UObject* WorldContextObject)
{
	/* 物品表挂在 GameState 上：服务器和客户端都有，查表统一走这里 */
	const UWorld* World = WorldContextObject ? WorldContextObject->GetWorld() : nullptr;
	if (World == nullptr) return nullptr;

	const AMy_GameState* GameState = World->GetGameState<AMy_GameState>();
	return GameState ? GameState->ItemTable : nullptr;
}

const FMy_LootTableRow* UMy_AuraAbilitySystemLibrary::FindLootRowForEnemy(const UObject* WorldContextObject, UClass* EnemyClass)
{
	UDataTable* LootTable = GetLootTable(WorldContextObject);
	if (LootTable == nullptr || EnemyClass == nullptr) return nullptr;

	/* 遍历所有行找 EnemyClass 匹配的那行。表就几十行，每次死亡扫一遍完全够；
	 * 用 IsChildOf 是为了以后做「精英哥布林」这种子类也能继承父类的掉落 */
	for (const TPair<FName, uint8*>& Pair : LootTable->GetRowMap())
	{
		const FMy_LootTableRow* Row = reinterpret_cast<const FMy_LootTableRow*>(Pair.Value);
		if (Row != nullptr && Row->EnemyClass != nullptr && EnemyClass->IsChildOf(Row->EnemyClass))
		{
			return Row;
		}
	}
	return nullptr;
}

TArray<FMy_LootDrop> UMy_AuraAbilitySystemLibrary::RollLoot(const FMy_LootTableRow& LootRow, int32 EnemyLevel, FRandomStream& RandomStream)
{
	/* 用 TMap 按物品 ID 合并：同一物品被抽中多次只出一条，数量相加 */
	TMap<FName, FMy_LootDrop> MergedDrops;

	for (const FMy_LootPool& Pool : LootRow.Pools)
	{
		/* 1) 先决定这个池抽几次（在 MinRolls~MaxRolls 之间随机） */
		const int32 MinRolls = FMath::Max(0, Pool.MinRolls);
		const int32 MaxRolls = FMath::Max(MinRolls, Pool.MaxRolls);
		const int32 Rolls = RandomStream.RandRange(MinRolls, MaxRolls);

		for (int32 RollIndex = 0; RollIndex < Rolls; ++RollIndex)
		{
			/* 2) 按等级门槛过滤候选，并累计总权重 */
			float TotalWeight = 0.f;
			for (const FMy_LootEntry& Entry : Pool.Entries)
			{
				if (Entry.Weight <= 0.f) continue;
				if (EnemyLevel < Entry.MinLevel) continue;
				if (Entry.MaxLevel > 0 && EnemyLevel > Entry.MaxLevel) continue;
				TotalWeight += Entry.Weight;
			}
			if (TotalWeight <= 0.f) continue;

			/* 3) 掷一个 [0, TotalWeight) 的数，看落在哪个条目上（权重越大越容易被抽中） */
			float Pick = RandomStream.FRandRange(0.f, TotalWeight);
			const FMy_LootEntry* ChosenEntry = nullptr;
			for (const FMy_LootEntry& Entry : Pool.Entries)
			{
				if (Entry.Weight <= 0.f) continue;
				if (EnemyLevel < Entry.MinLevel) continue;
				if (Entry.MaxLevel > 0 && EnemyLevel > Entry.MaxLevel) continue;

				Pick -= Entry.Weight;
				if (Pick < 0.f)
				{
					ChosenEntry = &Entry;
					break;
				}
			}
			if (ChosenEntry == nullptr) continue;

			/* 4) ItemRow 没填 = Empty 条目：这次什么都没掉 */
			const FName ItemId = ChosenEntry->ItemRow.RowName;
			if (!ChosenEntry->ItemRow.DataTable || ItemId.IsNone()) continue;

			/* 5) 在 MinCount~MaxCount 之间掷数量，再按物品合并 */
			const int32 MinCount = FMath::Max(1, ChosenEntry->MinCount);
			const int32 MaxCount = FMath::Max(MinCount, ChosenEntry->MaxCount);
			const int32 Count = RandomStream.RandRange(MinCount, MaxCount);

			FMy_LootDrop& Drop = MergedDrops.FindOrAdd(ItemId);
			Drop.ItemRow = ChosenEntry->ItemRow;
			Drop.Count += Count;
		}
	}

	/* TMap::Array() 返回的是 TPair<Key, Value> 数组，这里只要 Value（掉落结果） */
	TArray<FMy_LootDrop> Result;
	Result.Reserve(MergedDrops.Num());
	for (const TPair<FName, FMy_LootDrop>& Pair : MergedDrops)
	{
		Result.Add(Pair.Value);
	}
	return Result;
}
