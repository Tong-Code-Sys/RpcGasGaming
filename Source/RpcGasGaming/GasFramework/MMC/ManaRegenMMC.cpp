// Fill out your copyright notice in the Description page of Project Settings.


#include "ManaRegenMMC.h"


#include "RpcGasGaming/GasFramework/AttributeSet/RpcGasAttributeSet.h"
#include "RpcGasGaming/ProjectCore/Helpers/RpcGasHelpers.h"

UManaRegenMMC::UManaRegenMMC()
{
	MMC_ADD_CAPTURE(URpcGasAttributeSet,ManaRegen,Source,false)
}

float UManaRegenMMC::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	// 存放取出的属性值
	float ManaRegen = 0.0f;
	// 统一的评估参数
	FAggregatorEvaluateParameters EvalParams;
	GetCapturedAttributeMagnitude(RelevantAttributesToCapture[0], Spec, EvalParams, ManaRegen);
	return ManaRegen;
}
