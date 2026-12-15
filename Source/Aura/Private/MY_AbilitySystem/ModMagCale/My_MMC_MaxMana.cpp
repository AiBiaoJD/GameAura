// Copyright ABiao


#include "Aura/Public/My_AbilitySystem/ModMagCale/My_MMC_MaxMana.h"

#include "Aura/Public/My_AbilitySystem/My_AuraAttributeSet.h"
#include "My_Interraction/My_CombatInterface.h"

UMy_MMC_MaxMana::UMy_MMC_MaxMana()
{
	//初始化捕获属性
	IntelligenceDef = FGameplayEffectAttributeCaptureDefinition(UMy_AuraAttributeSet::GetIntelligenceAttribute(), EGameplayEffectAttributeCaptureSource::Source, false
	);


	//将捕获的属性添加到RelevantAttributesToCapture中
	RelevantAttributesToCapture.Add(IntelligenceDef);
}

float UMy_MMC_MaxMana::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const FGameplayTagContainer* SourceTag = Spec.CapturedSourceTags.GetAggregatedTags();
	const FGameplayTagContainer* TargetTag = Spec.CapturedTargetTags.GetAggregatedTags();


	FAggregatorEvaluateParameters EvaluateParameters;
	EvaluateParameters.SourceTags = SourceTag;
	EvaluateParameters.TargetTags = TargetTag;

	float Intelligence = 0.0f;
	GetCapturedAttributeMagnitude(IntelligenceDef, Spec, EvaluateParameters, Intelligence);
	Intelligence = FMath::Max(0.0f, Intelligence);

	/* SourceObject 是弱引用：套这张 GE 的那个 Pawn 销毁之后这里就是空指针（重生时会重算旧 GE） */
	int32 Level = 1;
	UObject* SourceObject = Spec.GetContext().GetSourceObject();
	if (SourceObject && SourceObject->Implements<UMy_CombatInterface>())
	{
		Level = IMy_CombatInterface::Execute_GetPlayerLevel(SourceObject);
	}


	return 100.0f + 8.0f * (Intelligence + 30.0f) + 10.0f * Level;
}
