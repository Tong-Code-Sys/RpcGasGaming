// Fill out your copyright notice in the Description page of Project Settings.


#include "DodgeCostMMC.h"

#include "RpcGasGaming/GasFramework/AttributeSet/RpcGasAttributeSet.h"

UDodgeCostMMC::UDodgeCostMMC()
{
	// 定义要捕获的"敏捷"属性
	FGameplayEffectAttributeCaptureDefinition AgilityCapture;
	AgilityCapture.AttributeToCapture = URpcGasAttributeSet::GetAgilityAttribute(); // 你的敏捷属性
	AgilityCapture.AttributeSource = EGameplayEffectAttributeCaptureSource::Source; // 目标（技能释放者自身）
	AgilityCapture.bSnapshot = false; // 一般不快照，取实时值
	RelevantAttributesToCapture.Add(AgilityCapture);
	
	// 定义要捕获的"等级"属性
	FGameplayEffectAttributeCaptureDefinition LevelCapture;
	LevelCapture.AttributeToCapture = URpcGasAttributeSet::GetCreatureLevelAttribute(); // 你的敏捷属性
	LevelCapture.AttributeSource = EGameplayEffectAttributeCaptureSource::Source; // 目标（技能释放者自身）
	LevelCapture.bSnapshot = false; // 一般不快照，取实时值
	RelevantAttributesToCapture.Add(LevelCapture);
}

float UDodgeCostMMC::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	// 存放取出的属性值
	float Agility = 0.0f;
	float Level = 0.0f;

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
			GetCapturedAttributeMagnitude(CaptureDef, Spec, EvalParams, Level);
		}
	}
	// 之后FinalCost可以修改为从DataTable获取
	float FinalCost = 30.f - (Agility * 0.1f) - (Level * 0.5f);
	FinalCost = FMath::Max(FinalCost, 5.0f);
	return -FinalCost;
}
