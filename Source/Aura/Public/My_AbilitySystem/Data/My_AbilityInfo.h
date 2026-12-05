// Copyright ABiao

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "My_AbilityInfo.generated.h"

/**
 * 
 */
class UGameplayAbility;

USTRUCT(BlueprintType)
struct FMy_AuraAbilityInfo
{
	GENERATED_BODY()
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag AbilityTag = FGameplayTag();
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag AbilityType = FGameplayTag();
	
	UPROPERTY(BlueprintReadOnly)
	FGameplayTag InputTag = FGameplayTag();

	UPROPERTY(BlueprintReadOnly)
	FGameplayTag StatusTag = FGameplayTag();

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	FGameplayTag CoolDownTag = FGameplayTag();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UTexture2D> Icon = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UMaterialInterface> Background = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	int32 LevelUpRequirement = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> AbilityClass = nullptr;
};


UCLASS()
class AURA_API UMy_AbilityInfo : public UDataAsset
{
	GENERATED_BODY()

public:
	FMy_AuraAbilityInfo FindAbilityInfoFromTag(const FGameplayTag& AbilityTag) const;

	/* 查不到就返回 false 且不报错：读档时存档里可能留着已删除 / 已改名的技能 Tag */
	bool TryFindAbilityInfoFromTag(const FGameplayTag& AbilityTag, FMy_AuraAbilityInfo& OutInfo) const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<FMy_AuraAbilityInfo> AbilityInformation;
};
