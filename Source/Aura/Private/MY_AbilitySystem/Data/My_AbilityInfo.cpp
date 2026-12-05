// Copyright ABiao


#include "Aura/Public/My_AbilitySystem/Data/My_AbilityInfo.h"

#include "Aura/AuraLogChannels.h"

FMy_AuraAbilityInfo UMy_AbilityInfo::FindAbilityInfoFromTag(const FGameplayTag& AbilityTag) const
{
	FMy_AuraAbilityInfo Info;
	if (TryFindAbilityInfoFromTag(AbilityTag, Info))
	{
		return Info;
	}
	UE_LOG(LogAura, Error, TEXT("Can not find info form AbilityTag [%s] on AbilityInfo [%s]"), *AbilityTag.ToString(), *GetNameSafe(this));
	return FMy_AuraAbilityInfo();
}

bool UMy_AbilityInfo::TryFindAbilityInfoFromTag(const FGameplayTag& AbilityTag, FMy_AuraAbilityInfo& OutInfo) const
{
	for (const FMy_AuraAbilityInfo& info : AbilityInformation)
	{
		if (info.AbilityTag == AbilityTag)
		{
			OutInfo = info;
			return true;
		}
	}
	return false;
}
