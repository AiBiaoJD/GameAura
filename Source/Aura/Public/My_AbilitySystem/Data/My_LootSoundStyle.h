// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "My_LootSoundStyle.generated.h"

class USoundBase;

/*
 * 拾取音效的全局样式（一个 DataAsset 管所有掉落物）
 *
 * 用法：
 *   1. 内容浏览器右键 → Miscellaneous → Data Asset → 选 My_LootSoundStyle → 命名 DA_LootSoundStyle；
 *   2. 在 PickupSound 里选一个 SoundBase（SoundWave / SoundCue 都行）；
 *   3. 打开 BP_MyGameState → 类默认值 → My_Loot → Loot Sound Style 选这个资产；
 *   4. 为空或不勾 bEnablePickupSound 就不播（静默，不报错）。
 */
UCLASS(BlueprintType)
class AURA_API UMy_LootSoundStyle : public UDataAsset
{
	GENERATED_BODY()

public:
	/* 总开关：关掉就不播捡起音效 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Sound")
	bool bEnablePickupSound = true;

	/* 捡起音效：客户端收到拾取通知时播 2D 音效，只有捡到的人听到 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Sound")
	TObjectPtr<USoundBase> PickupSound;

	/* 音量倍率 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Sound", meta = (ClampMin = "0.0"))
	float PickupVolume = 1.f;

	/* 音高随机范围：连续捡起时声音不完全一样，减少单调感 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Sound", meta = (ClampMin = "0.01"))
	float PickupPitchMin = 0.95f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "My_Loot Sound", meta = (ClampMin = "0.01"))
	float PickupPitchMax = 1.05f;
};
