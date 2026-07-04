// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthRegenMMC.h"


#include "RpcGasGaming/GasFramework/AttributeSet/RpcGasAttributeSet.h"
#include "RpcGasGaming/ProjectCore/Helpers/RpcGasHelpers.h"

UHealthRegenMMC::UHealthRegenMMC()
{
	MMC_ADD_CAPTURE(URpcGasAttributeSet,HealthRegen,Source,false)
}

float UHealthRegenMMC::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	// 存放取出的属性值
	float HealthRegen = 0.0f;
	// 统一的评估参数
	FAggregatorEvaluateParameters EvalParams;
	GetCapturedAttributeMagnitude(RelevantAttributesToCapture[0], Spec, EvalParams, HealthRegen);
	
	return HealthRegen;
}
