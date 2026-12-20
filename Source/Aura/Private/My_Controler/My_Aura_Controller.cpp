// Copyright ABiao


#include "My_Controler/My_Aura_Controller.h"
#include "Aura/Aura.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "My_AuraGamePlayTags_Singleton.h"
#include "NavigationPath.h"
#include "NavigationSystem.h"
#include "NiagaraFunctionLibrary.h"
#include "GameFramework/Character.h"
#include "My_AbilityActor/My_MagicCircle.h"
#include "My_Input/My_AuraEnhancedInputComponent.h"
#include "My_Interraction/My_Enemy_Interface.h"
#include "My_Interraction/My_HighlightInterface.h"
#include "My_UI/Widget/My_DamageTextComponent.h"
#include "My_EffectActor/My_LootPickup.h"
#include "My_AbilitySystem/Data/My_LootTable.h"
#include "My_AbilitySystem/Data/My_LootSoundStyle.h"
#include "My_AbilitySystem/My_AuraAbilitySystemLibrary.h"
#include "My_GameMode/My_GameState.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "Engine/DataTable.h"
#include "Engine/Texture2D.h"

AMy_Aura_Controller::AMy_Aura_Controller()
{
	bReplicates = true;
	Spline = CreateDefaultSubobject<USplineComponent>("Spline");
}

void AMy_Aura_Controller::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);
	CursorTrace();
	UpdateMagicCircleLocation();
	AutoRun();
}

void AMy_Aura_Controller::ShowMagicCircle(UMaterialInterface* DecalMaterial)
{
	/*
	 * 技能指示器是「操作者自己的 UI」，不是世界里的物体：
	 *   - 服务器没有真实鼠标，CursorHit 永远是零，生成出来只会钉在原点
	 *   - 别的客户端也不该看到，那是别人的准星
	 * 所以只在本地控制器上生成，配合 MagicCircle 的 bReplicates=false 保证不复制出去。
	 */
	if (!IsLocalController()) return;

	// 注意：光标显隐不在这里管，统一由 CursorTrace() 按"是否指着敌人"决定
	if (!IsValid(MagicCircle)) // 无效才创建
	{
		MagicCircle = GetWorld()->SpawnActor<AMy_MagicCircle>(MagicCircleClass);
	}

	if (IsValid(MagicCircle))
	{
		MagicCircle->SetMagicCircleMaterial(DecalMaterial);
	}
}

void AMy_Aura_Controller::HideMagicCircle()
{
	if (!IsLocalController()) return;

	if (IsValid(MagicCircle))
	{
		MagicCircle->Destroy();
	}
}

void AMy_Aura_Controller::UpdateMagicCircleLocation()
{
	if (!IsLocalController() || !IsValid(MagicCircle)) return;

	/*
	 * 圆环位置单独发一条射线，用 My_ExcludePlayer 通道：
	 * 角色在这个通道上 Ignore，射线穿过他们直接打到地面，命中点不会在胶囊表面来回跳。
	 *
	 * 必须要求 bBlockingHit：鼠标指向天空时射线打不到东西，
	 * ImpactPoint 是零向量，圆环会被拽到世界原点。打空时保持上一帧位置，比瞬移合理。
	 */
	GetHitResultUnderCursor(ECC_MyExcludePlayer, false, MagicCircleHit);
	if (MagicCircleHit.bBlockingHit)
	{
		MagicCircle->SetActorLocation(MagicCircleHit.ImpactPoint);
	}
}

void AMy_Aura_Controller::ClientShowDamageNum_Implementation(float DamageAmount, ACharacter* TargetCharacter, bool IsBlockedHit, bool IsCriticalHit)
{
	// 防御性检查：确保目标有效、组件类有效，且是本地客户端
	if (IsValid(TargetCharacter) && DamageTextComponentClass && IsLocalController())
	{
		UMy_DamageTextComponent* DamageText = NewObject<UMy_DamageTextComponent>(TargetCharacter, DamageTextComponentClass);
		DamageText->RegisterComponent(); //必须注册显示Widget
		DamageText->AttachToComponent(TargetCharacter->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
		DamageText->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
		DamageText->SetDamageText(DamageAmount, IsBlockedHit, IsCriticalHit);
	}
}

void AMy_Aura_Controller::ClientShowDeathUI_Implementation(float Duration)
{
	/* 和伤害数字同一层：UI 的创建与显示都在 Controller / 蓝图这边，角色不碰 UI */
	OnDeathUI(Duration);
}

void AMy_Aura_Controller::ClientNotifyItemGained_Implementation(FName ItemId, int32 Count)
{
	FMy_ItemGainEntry Entry;
	Entry.ItemId = ItemId;
	Entry.Count = Count;
	FillItemDisplayInfo(ItemId, Entry.DisplayName, Entry.RarityColor, Entry.Icon);

	/* 捡起音效：客户端本地播 2D 音效，只有捡到的人听到；样式为空 / 没配音效就静默 */
	if (const AMy_GameState* GameState = GetWorld() ? GetWorld()->GetGameState<AMy_GameState>() : nullptr)
	{
		if (const UMy_LootSoundStyle* SoundStyle = GameState->LootSoundStyle.Get())
		{
			if (SoundStyle->bEnablePickupSound && SoundStyle->PickupSound != nullptr)
			{
				const float PitchMin = FMath::Min(SoundStyle->PickupPitchMin, SoundStyle->PickupPitchMax);
				const float PitchMax = FMath::Max(SoundStyle->PickupPitchMin, SoundStyle->PickupPitchMax);
				UGameplayStatics::PlaySound2D(this, SoundStyle->PickupSound, SoundStyle->PickupVolume, FMath::FRandRange(PitchMin, PitchMax));
			}
		}
	}

	OnItemGained(Entry);
}

void AMy_Aura_Controller::FillItemDisplayInfo(FName ItemId, FText& OutDisplayName, FLinearColor& OutRarityColor, TObjectPtr<UTexture2D>& OutIcon) const
{
	/* 物品表挂在 GameState 上（客户端也能读到）；查不到行时兜底显示 ItemId */
	UDataTable* ItemTable = UMy_AuraAbilitySystemLibrary::GetItemTable(this);
	const FMy_ItemRow* Row = ItemTable ? ItemTable->FindRow<FMy_ItemRow>(ItemId, TEXT("AMy_Aura_Controller::FillItemDisplayInfo")) : nullptr;
	if (Row != nullptr)
	{
		OutDisplayName = Row->DisplayName;
		OutRarityColor = GetItemRarityColor(Row->Rarity);
		OutIcon = Row->Icon.LoadSynchronous();
	}
	if (OutDisplayName.IsEmpty())
	{
		OutDisplayName = FText::FromName(ItemId);
	}
}

void AMy_Aura_Controller::AddNearbyLoot(AMy_LootPickup* Pickup)
{
	if (Pickup == nullptr) return;

	NearbyLootActors.AddUnique(Pickup);
	RefreshNearbyLoot();
}

void AMy_Aura_Controller::RemoveNearbyLoot(AMy_LootPickup* Pickup)
{
	if (Pickup == nullptr) return;

	if (NearbyLootActors.Remove(Pickup) > 0)
	{
		RefreshNearbyLoot();
	}
}

void AMy_Aura_Controller::RefreshNearbyLoot()
{
	/* 只有本地玩家的 Controller 需要这份列表（入口的 Overlap 已经过滤过，这里再兜一层） */
	if (!IsLocalController()) return;

	/* 已经销毁 / 被捡走的先清掉 */
	NearbyLootActors.RemoveAll([](const TWeakObjectPtr<AMy_LootPickup>& Weak)
	{
		return !Weak.IsValid();
	});

	const APawn* MyPawn = GetPawn();

	TArray<FMy_NearbyLootEntry> Entries;
	Entries.Reserve(NearbyLootActors.Num());

	for (const TWeakObjectPtr<AMy_LootPickup>& Weak : NearbyLootActors)
	{
		const AMy_LootPickup* Pickup = Weak.Get();
		if (Pickup == nullptr) continue;

		/* ItemId 还没复制到客户端的拾取物先不显示（OnRep_ItemId 到达后会再刷一次） */
		if (Pickup->GetItemId().IsNone()) continue;

		FMy_NearbyLootEntry& Entry = Entries.AddDefaulted_GetRef();
		Entry.ItemId = Pickup->GetItemId();
		Entry.Count = Pickup->GetCount();
		Entry.Distance = MyPawn ? FVector::Dist(MyPawn->GetActorLocation(), Pickup->GetActorLocation()) : 0.f;

		FillItemDisplayInfo(Entry.ItemId, Entry.DisplayName, Entry.RarityColor, Entry.Icon);
	}

	/* 离得近的排前面 */
	Entries.Sort([](const FMy_NearbyLootEntry& A, const FMy_NearbyLootEntry& B)
	{
		return A.Distance < B.Distance;
	});

	OnNearbyLootChanged(Entries);
}


void AMy_Aura_Controller::AutoRun()
{
	APawn* ControlledPawn = GetPawn();
	if (ControlledPawn && bAutoRunning)
	{
		/*
		 * 当LMB的Release回调函数,正确设置Spline和bAutoRunning为真,启动自动寻路
		 */
		const FVector LocationOnSpline = Spline->FindLocationClosestToWorldLocation(ControlledPawn->GetActorLocation(), ESplineCoordinateSpace::World);
		const FVector Direction = Spline->FindDirectionClosestToWorldLocation(LocationOnSpline, ESplineCoordinateSpace::World);
		ControlledPawn->AddMovementInput(Direction);

		const float DistanceToDestination = (LocationOnSpline - CachedDestination).Length();
		if (DistanceToDestination <= AutoRunningAcceptanceRadius)
		{
			bAutoRunning = false;
		}
	}
}


//检查鼠标点击物体的一些函数
void AMy_Aura_Controller::CursorTrace()
{
	/*
	 * 射线每帧都要更新，不能因为「禁止高亮」就整段跳过：
	 * MagicCircle 的位置完全靠 CursorHit 驱动，而施法期间玩家身上挂着
	 * Block_CursorTrace 标签 —— 一旦这里提前返回，圆环就钉在原地不动了。
	 * 所以「要不要高亮」和「要不要更新射线」是两件事，拆开处理。
	 *
	 * 这里固定用 ECC_Visibility：它要能打到敌人，高亮和光标显隐都靠它。
	 * 圆环的位置由 UpdateMagicCircleLocation 单独发一条 My_ExcludePlayer 射线拿，
	 * 两条射线互不干扰，所以圆环显示期间鼠标指到敌人依然会高亮、光标依然会隐藏。
	 */
	GetHitResultUnderCursor(ECC_Visibility, false, CursorHit);

	/*
	 * 两个 Cast 各回答一个问题，谁也不能替代谁：
	 *   IMy_HighlightInterface —— 要不要描边（敌人、存档点、传送门都算）
	 *   IMy_Enemy_Interface     —— 能不能被技能锁定、要不要藏光标（只有敌人算）
	 * 合成一次 Cast 的话，就等于逼着传送门去冒充敌人才能亮
	 */
	if (GetAuraASC() && GetAuraASC()->HasMatchingGameplayTag(FMy_AuraGameplayTags::GetInstance().My_Player_Block_CursorTrace))
	{
		UpdateHighlight(nullptr);
		ThisActor = nullptr;
	}
	else
	{
		/* 打空时 HitActor 是 nullptr：高亮和光标一起被清掉。
		 * 以前整段被 if (bBlockingHit) 包着，鼠标移到空地时高亮会残留 */
		AActor* HitActor = CursorHit.bBlockingHit ? CursorHit.GetActor() : nullptr;

		UpdateHighlight(Cast<IMy_HighlightInterface>(HitActor));
		ThisActor = Cast<IMy_Enemy_Interface>(HitActor);
	}

	// 全函数唯一的出口：光标显隐统一在这里决定，不跟具体技能挂钩
	UpdateMouseCursor(ThisActor != nullptr);
}

void AMy_Aura_Controller::UpdateHighlight(IMy_HighlightInterface* NewActor)
{
	/* 每帧都调，但只有目标换了才动组件 —— SetRenderCustomDepth 会触发渲染状态变更，
	 * 每帧无脑刷一遍没必要 */
	if (NewActor == ThisHighlightActor) return;

	if (ThisHighlightActor) ThisHighlightActor->UnHighlightActor();
	if (NewActor) NewActor->HighlightActor();

	ThisHighlightActor = NewActor;
}

void AMy_Aura_Controller::UpdateMouseCursor(bool bOverEnemy)
{
	// bOverEnemy         世界现状：本帧鼠标是否在敌人身上
	// bHideCursorOnEnemy 我的策略：要不要隐藏
	// bCursorHiddenByMe  我的历史：上次的意图，决定这次该不该动手

	const bool bWantHide = bOverEnemy && bHideCursorOnEnemy;

	// 意图没变就不碰 bShowMouseCursor，把它让给别人（UI 等）管。
	// 注意：它可能和光标实际状态不一致，这是故意的——记的是意图，不是现状
	if (bCursorHiddenByMe == bWantHide) return;

	bCursorHiddenByMe = bWantHide;
	bShowMouseCursor = !bWantHide;
}


void AMy_Aura_Controller::BeginPlay()
{
	Super::BeginPlay();
	check(AuraContext);

	//子系统
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	//其他客户端的subsystem是空，不能用check，因为是合理的，直接跳过
	if (Subsystem)
	{
		//子系统关联输入上下文
		Subsystem->AddMappingContext(AuraContext, 0);
	}


	//鼠标设置
	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Default;

	//用于设置游戏和 UI 的输入模式
	FInputModeGameAndUI InputModeData;
	InputModeData.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputModeData.SetHideCursorDuringCapture(false);
	SetInputMode((InputModeData));
}

void AMy_Aura_Controller::SetupInputComponent()
{
	Super::SetupInputComponent();

	UMy_AuraEnhancedInputComponent* AuraInputComponent = CastChecked<UMy_AuraEnhancedInputComponent>(InputComponent);

	//处理input Action,将设备输入绑定到input Action,在设备输入调用函数Move
	AuraInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMy_Aura_Controller::Move);
	AuraInputComponent->BindAction(ShiftAction, ETriggerEvent::Started, this, &AMy_Aura_Controller::ShiftPressed);
	AuraInputComponent->BindAction(ShiftAction, ETriggerEvent::Completed, this, &AMy_Aura_Controller::ShiftRelease);
	AuraInputComponent->BindAbilityAction(InputConfig, this, &ThisClass::AbilityInputTagPressed, &ThisClass::AbilityInputTagReleased, &ThisClass::AbilityInputTagHeld);
}

void AMy_Aura_Controller::Move(const FInputActionValue& InputActionValue)
{
	if (GetAuraASC() && GetAuraASC()->HasMatchingGameplayTag(FMy_AuraGameplayTags::GetInstance().My_Player_Block_InputPressed))
	{
		return;
	}
	bAutoRunning = false;
	const FVector2D InputAxisVector = InputActionValue.Get<FVector2D>();

	const FRotator Rotation = GetControlRotation();
	const FRotator YawRotation(0.0f, Rotation.Yaw, 0.0f);

	const FVector ForwardDir = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightdDir = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	if (APawn* ControlledPawn = GetPawn())
	{
		//这里InputAxisVector.Y向前，是因为我们定义action中y为前进
		//而世界中x是前进,所有dir那里用了X
		ControlledPawn->AddMovementInput(ForwardDir, InputAxisVector.Y);
		ControlledPawn->AddMovementInput(RightdDir, InputAxisVector.X);
	}
}


void AMy_Aura_Controller::AbilityInputTagPressed(FGameplayTag InputTag)
{
	if (GetAuraASC() && GetAuraASC()->HasMatchingGameplayTag(FMy_AuraGameplayTags::GetInstance().My_Player_Block_InputPressed))
	{
		return;
	}
	if (InputTag.MatchesTagExact(FMy_AuraGameplayTags::GetInstance().My_InputTag_LMB))
	{
		bTargeting = ThisActor ? true : false; // 废弃：改为LMB统一攻击
		bAutoRunning = false;
	}
	if (GetAuraASC()) GetAuraASC()->AbilityInputTagPressed(InputTag);
}


void AMy_Aura_Controller::AbilityInputTagHeld(FGameplayTag InputTag)
{
	if (GetAuraASC() && GetAuraASC()->HasMatchingGameplayTag(FMy_AuraGameplayTags::GetInstance().My_Player_Block_InputHeld))
	{
		return;
	}

	// 不是左键点击
	if (!InputTag.MatchesTagExact(FMy_AuraGameplayTags::GetInstance().My_InputTag_LMB))
	{
		if (GetAuraASC()) GetAuraASC()->AbilityInputTagHeld(InputTag);
		return;
	}

	// if (GetAuraASC()) GetAuraASC()->AbilityInputTagHeld(InputTag); // 【测试注释：恢复点击移动】

	// 左键点击敌人,激活相应Ability 【废弃：改为LMB统一攻击，不再区分敌人/地面】
	if (bTargeting || bShiftKeyDown)
	{
		if (GetAuraASC()) GetAuraASC()->AbilityInputTagHeld(InputTag);
	}
	// 左键长按地面,进行移动
	else
	{
		FollowTime += GetWorld()->GetDeltaSeconds();
		if (CursorHit.bBlockingHit) CachedDestination = CursorHit.Location;
		if (APawn* ControlledPawn = GetPawn())
		{
			FVector Direction = (CachedDestination - ControlledPawn->GetActorLocation()).GetSafeNormal();
			ControlledPawn->AddMovementInput(Direction);
		}
	}
}

void AMy_Aura_Controller::AbilityInputTagReleased(FGameplayTag InputTag)
{
	if (GetAuraASC() && GetAuraASC()->HasMatchingGameplayTag(FMy_AuraGameplayTags::GetInstance().My_Player_Block_InputReleased))
	{
		return;
	}
	// 不是左键点击
	if (!InputTag.MatchesTagExact(FMy_AuraGameplayTags::GetInstance().My_InputTag_LMB))
	{
		if (GetAuraASC()) GetAuraASC()->AbilityInputTagReleased(InputTag);
		return;
	}

	// 左键松手不是点击敌人,也不是按Shift — 点击移动寻路 【废弃：改为LMB统一攻击】
	if (!bTargeting && !bShiftKeyDown)
	{
		const APawn* ControlledPawn = GetPawn();
		if (FollowTime <= ShortPressThreshold && ControlledPawn)
		{
			/* 点的是可交互物体时，改用物体自己指定的落脚点，而不是射线打中的表面点。
			 * 存档点 / 传送门在接口里给了箭头位置；敌人没实现，返回 false，仍按命中点走 */
			if (ThisHighlightActor)
			{
				FVector MoveToLocation;
				if (ThisHighlightActor->GetMoveToLocation(MoveToLocation))
				{
					CachedDestination = MoveToLocation;
				}
			}

			// 获取导航系统
			UNavigationSystemV1* NavSystem = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
			if (!NavSystem) return;

			// 查找路径
			if (UNavigationPath* NavigationPath = UNavigationSystemV1::FindPathToLocationSynchronously(this, ControlledPawn->GetActorLocation(), CachedDestination))
			{
				// 清除旧的 Spline 点
				Spline->ClearSplinePoints();

				// 遍历路径点并添加到 Spline
				for (const FVector& PathLoc : NavigationPath->PathPoints)
				{
					Spline->AddSplinePoint(PathLoc, ESplineCoordinateSpace::World);
					//DrawDebugSphere(GetWorld(), PathLoc, 8.f, 8.f, FColor::Blue, false, 1.0f); // 绘制路径点
				}

				// 更新目标点为路径的最后一个点
				if (NavigationPath->PathPoints.Num() > 0)
				{
					CachedDestination = NavigationPath->PathPoints[NavigationPath->PathPoints.Num() - 1];
				}
				bAutoRunning = true;
			}
			if (GetAuraASC() && !GetAuraASC()->HasMatchingGameplayTag(FMy_AuraGameplayTags::GetInstance().My_Player_Block_InputPressed))
			{
				UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ClickedNiagaraSystem, CachedDestination);
			}
		}
		FollowTime = 0.0f;
		bTargeting = false;
	}
	else
	{
		if (GetAuraASC()) GetAuraASC()->AbilityInputTagReleased(InputTag);
	}
}


// 确保只cast一次,避免在InputAction回调函数,每帧调用
UMy_AuraAbilitySystemComponent* AMy_Aura_Controller::GetAuraASC()
{
	if (AuraAbilitySystemComponent == nullptr)
	{
		AuraAbilitySystemComponent = Cast<UMy_AuraAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn()));
	}
	return AuraAbilitySystemComponent;
}
