// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputMappingContext.h"
#include "Components/SplineComponent.h"
#include "Aura/Public/My_AbilitySystem/My_AuraAbilitySystemComponent.h"
#include "My_Input/My_AuraInputConfig.h"
#include "My_Aura_Controller.generated.h"


class AMy_MagicCircle;
class UMaterialInterface;
class UNiagaraSystem;
class UDamageTextComponent;
class UMy_DamageTextComponent;
class IMy_Enemy_Interface;
class IMy_HighlightInterface;
/**
 *
 */
UCLASS()
class AURA_API AMy_Aura_Controller : public APlayerController
{
	GENERATED_BODY()

public:
	AMy_Aura_Controller();
	virtual void PlayerTick(float DeltaTime) override;

	UFUNCTION(Client, Reliable)
	void ClientShowDamageNum(float DamageAmount, ACharacter* TargetCharacter, bool IsBlockedHit, bool IsCriticalHit);

	/* 死亡提示：Client RPC 只在拥有者客户端执行（主机自己就是本机），不会发给别人 */
	UFUNCTION(Client, Reliable)
	void ClientShowDeathUI(float Duration);

	/* 拾取提示：Client RPC 只发给捡到东西的那个客户端 */
	UFUNCTION(Client, Reliable)
	void ClientShowLootToast(const FString& ItemName, int32 Count);

	UFUNCTION(BlueprintCallable)
	void ShowMagicCircle(UMaterialInterface* DecalMaterial = nullptr);
	UFUNCTION(BlueprintCallable)
	void HideMagicCircle();

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	/* 蓝图实现：创建并显示死亡提示（MY_BP_AuraController 里接） */
	UFUNCTION(BlueprintImplementableEvent)
	void OnDeathUI(float Duration);

	/* 蓝图实现：显示拾取提示，如「获得 哥布林牙 x2」（MY_BP_AuraController 里接 Toast） */
	UFUNCTION(BlueprintImplementableEvent)
	void OnLootToast(const FString& ItemName, int32 Count);

private:
	UPROPERTY(EditAnywhere, Category = "My_Input")
	TObjectPtr<UInputMappingContext> AuraContext;

	UPROPERTY(EditAnywhere, Category = "My_Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditAnywhere, Category = "My_Input")
	TObjectPtr<UInputAction> ShiftAction;

	bool bShiftKeyDown = false;


	void Move(const FInputActionValue& InputActionValue);
	void ShiftPressed() { bShiftKeyDown = true; };
	void ShiftRelease() { bShiftKeyDown = false; };
	void AbilityInputTagPressed(FGameplayTag InputTag);
	void AbilityInputTagHeld(FGameplayTag InputTag);
	void AbilityInputTagReleased(FGameplayTag InputTag);


	/*
	 * 鼠标高亮部分
	 */
	void CursorTrace();
	FHitResult CursorHit;         // 高亮 / 光标判定用：ECC_Visibility，能打到敌人
	FHitResult MagicCircleHit;    // 圆环定位用：My_ExcludePlayer，穿过角色直接打地面
	//TObjectPtr 只能用于 UObject 的派生类，不能用于接口，所以这里不用Tobject建立指针

	/* 光标 / 技能判定：鼠标下是不是敌人。决定光标显隐、LMB 是攻击还是移动 */
	IMy_Enemy_Interface* ThisActor = nullptr;

	/* 高亮判定：鼠标下是不是可高亮物体（敌人、存档点、传送门）。和上面那个完全独立 */
	IMy_HighlightInterface* ThisHighlightActor = nullptr;

	/* 高亮状态的唯一入口：目标变了才动组件，每帧调用无害 */
	void UpdateHighlight(IMy_HighlightInterface* NewActor);

	/*
	 * 鼠标光标显隐
	 * 默认显示，只有鼠标停在敌人身上才隐藏；跟具体技能无关
	 */
	void UpdateMouseCursor(bool bOverEnemy);

	UPROPERTY(EditDefaultsOnly, Category = "My_Mouse")
	bool bHideCursorOnEnemy = true; // 总开关，关掉就永不隐藏光标

	// 我上次的意图（true = 我想藏）。只在意图翻转时才写 bShowMouseCursor，
	// 避免每帧覆盖 UI 那边设置的光标状态
	bool bCursorHiddenByMe = false;

	/*
	 * AbilityInput
	 */
	UPROPERTY(EditAnywhere, Category = "My_Input")
	TObjectPtr<UMy_AuraInputConfig> InputConfig;

	UPROPERTY()
	TObjectPtr<UMy_AuraAbilitySystemComponent> AuraAbilitySystemComponent;

	UMy_AuraAbilitySystemComponent* GetAuraASC();


	/*
	 * ClickToMove
	 */

	FVector CachedDestination = FVector::Zero();
	float FollowTime = 0.f;
	bool bAutoRunning = false;
	bool bTargeting = false; //鼠标是否点击敌人，用来处理鼠标左键多种Ability
	float ShortPressThreshold = 0.5f; //短按的阀值

	UPROPERTY(EditDefaultsOnly)
	float AutoRunningAcceptanceRadius = 50.0f; //自动寻路停止距离
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USplineComponent> Spline;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UNiagaraSystem> ClickedNiagaraSystem;

	void AutoRun();

	/* Damage Text Show */
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UMy_DamageTextComponent> DamageTextComponentClass;


	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<AMy_MagicCircle> MagicCircleClass; // 存 BP_MagicCircle 这个 UClass（图纸）

	UPROPERTY()
	TObjectPtr<AMy_MagicCircle> MagicCircle; // 存 Spawn 出来的那一个实例（实物）

	void UpdateMagicCircleLocation();
};
