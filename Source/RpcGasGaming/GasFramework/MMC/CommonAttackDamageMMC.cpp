// Fill out your copyright notice in the Description page of Project Settings.


#include "CommonAttackDamageMMC.h"

#include "RpcGasGaming/GasFramework/AttributeSet/RpcGasAttributeSet.h"
#include "RpcGasGaming/ProjectCore/Helpers/RpcGasHelpers.h"
#include "RpcGasGaming/RpcGasLibrary/RpcGasFormulaLibrary.h"

UCommonAttackDamageMMC::UCommonAttackDamageMMC()
{
	MMC_ADD_CAPTURE(URpcGasAttributeSet,Strength,Source,false)
	MMC_ADD_CAPTURE(URpcGasAttributeSet,Agility,Source,false)
}

float UCommonAttackDamageMMC::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	// 存放取出的属性值
	float CurrentStrength = 0.0f;
	float CurrentAgility = 0.0f;
	// 统一的评估参数
	FAggregatorEvaluateParameters EvalParams;
	for (const FGameplayEffectAttributeCaptureDefinition& CaptureDef : RelevantAttributesToCapture)
	{
		// 判断当前是哪个属性，做不同处理
		if (CaptureDef.AttributeToCapture == URpcGasAttributeSet::GetStrengthAttribute())
		{
			GetCapturedAttributeMagnitude(CaptureDef, Spec, EvalParams, CurrentStrength);
		}
		else if (CaptureDef.AttributeToCapture == URpcGasAttributeSet::GetAgilityAttribute())
		{
			GetCapturedAttributeMagnitude(CaptureDef, Spec, EvalParams, CurrentAgility);
		}
	}
	float Damage = URpcGasFormulaLibrary::CalculateComboAttackDamage(CurrentStrength, CurrentAgility);
	return -Damage;
}
