// Fill out your copyright notice in the Description page of Project Settings.


#include "StaminaRegenMMC.h"


#include "RpcGasGaming/GasFramework/AttributeSet/RpcGasAttributeSet.h"
#include "RpcGasGaming/ProjectCore/Helpers/RpcGasHelpers.h"

UStaminaRegenMMC::UStaminaRegenMMC()
{
	MMC_ADD_CAPTURE(URpcGasAttributeSet,StaminaRegen,Source,false)
}

float UStaminaRegenMMC::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	// 存放取出的属性值
	float StaminaRegen = 0.0f;
	// 统一的评估参数
	FAggregatorEvaluateParameters EvalParams;
	GetCapturedAttributeMagnitude(RelevantAttributesToCapture[0], Spec, EvalParams, StaminaRegen);
	return StaminaRegen;
}
