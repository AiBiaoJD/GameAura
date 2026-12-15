// Copyright ABiao


#include "Aura/Public/My_AbilitySystem/ModMagCale/My_MMC_MaxHealth.h"

#include "Aura/Public/My_AbilitySystem/My_AuraAttributeSet.h"
#include "My_Interraction/My_CombatInterface.h"

UMy_MMC_MaxHealth::UMy_MMC_MaxHealth()
{
	//初始化捕获属性
	VigorDef = FGameplayEffectAttributeCaptureDefinition(UMy_AuraAttributeSet::GetVIgorAttribute(), EGameplayEffectAttributeCaptureSource::Source, false);

	//将捕获的属性添加到RelevantAttributesToCapture中
	RelevantAttributesToCapture.Add(VigorDef);
}

float UMy_MMC_MaxHealth::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	// Get Tags from source and target
	const FGameplayTagContainer* SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	const FGameplayTagContainer* TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();

	//属性聚合器的评估过程提供上下文信息
	FAggregatorEvaluateParameters EvaluateParameters;
	EvaluateParameters.SourceTags = SourceTags;
	EvaluateParameters.TargetTags = TargetTags;

	float Vigor = 0.0f;
	GetCapturedAttributeMagnitude(VigorDef, Spec, EvaluateParameters, Vigor);
	Vigor = FMath::Max(Vigor, 0.0f);

	//CombatInterface是在Character_base中的,这样父类的指针可以调用不同子类的函数
	/* SourceObject 是弱引用：套这张 GE 的那个 Pawn 销毁之后这里就是空指针（重生时会重算旧 GE） */
	int32 Level = 1;
	UObject* SourceObject = Spec.GetContext().GetSourceObject();
	if (SourceObject && SourceObject->Implements<UMy_CombatInterface>())
	{
		Level = IMy_CombatInterface::Execute_GetPlayerLevel(SourceObject);
	}

	return 100.0f + 8.0f * (Vigor+30.0f) + 10.0f * Level;
}





