// Fill out your copyright notice in the Description page of Project Settings.


#include "ComboAttackCostMMC.h"

#include "RpcGasGaming/GasFramework/AttributeSet/RpcGasAttributeSet.h"
#include "RpcGasGaming/ProjectCore/Helpers/RpcGasHelpers.h"
#include "RpcGasGaming/RpcGasLibrary/RpcGasFormulaLibrary.h"

UComboAttackCostMMC::UComboAttackCostMMC()
{
	// 定义要捕获的"敏捷"属性
	MMC_ADD_CAPTURE(URpcGasAttributeSet,Strength,Source,false)
}

float UComboAttackCostMMC::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	// 存放取出的属性值
	float Strength = 0.0f;
	// 统一的评估参数
	FAggregatorEvaluateParameters EvalParams;
	GetCapturedAttributeMagnitude(RelevantAttributesToCapture[0], Spec, EvalParams, Strength);
	float FinalCost = URpcGasFormulaLibrary::CalculateComboAttackCost(Strength);
	return -FinalCost;
}
