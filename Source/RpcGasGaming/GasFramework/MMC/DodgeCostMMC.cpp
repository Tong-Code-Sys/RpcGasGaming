// Fill out your copyright notice in the Description page of Project Settings.


#include "DodgeCostMMC.h"

#include "RpcGasGaming/GasFramework/AttributeSet/RpcGasAttributeSet.h"
#include "RpcGasGaming/ProjectCore/Helpers/RpcGasHelpers.h"
#include "RpcGasGaming/RpcGasLibrary/RpcGasFormulaLibrary.h"


UDodgeCostMMC::UDodgeCostMMC()
{
	// 定义要捕获的"敏捷"属性
	MMC_ADD_CAPTURE(URpcGasAttributeSet,Agility,Source,false)
	// 定义要捕获的"等级"属性
	MMC_ADD_CAPTURE(URpcGasAttributeSet,CreatureLevel,Source,false)
}

float UDodgeCostMMC::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	// 存放取出的属性值
	float Agility = 0.0f;
	float CreatureLevel = 0.0f;

	// 统一的评估参数
	FAggregatorEvaluateParameters EvalParams;

	// 遍历所有捕获的属性
	for (const FGameplayEffectAttributeCaptureDefinition& CaptureDef : RelevantAttributesToCapture)
	{
		// 判断当前是哪个属性，做不同处理
		if (CaptureDef.AttributeToCapture == URpcGasAttributeSet::GetAgilityAttribute())
		{
			GetCapturedAttributeMagnitude(CaptureDef, Spec, EvalParams, Agility);
		}
		else if (CaptureDef.AttributeToCapture == URpcGasAttributeSet::GetCreatureLevelAttribute())
		{
			GetCapturedAttributeMagnitude(CaptureDef, Spec, EvalParams, CreatureLevel);
		}
	}
	float FinalCost = URpcGasFormulaLibrary::CalculateDodgeCost(CreatureLevel,Agility);
	return -FinalCost;
}
