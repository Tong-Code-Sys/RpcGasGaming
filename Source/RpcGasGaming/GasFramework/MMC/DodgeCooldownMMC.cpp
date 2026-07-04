// Fill out your copyright notice in the Description page of Project Settings.


#include "DodgeCooldownMMC.h"
#include "AbilitySystemGlobals.h"
#include "RpcGasGaming/GasFramework/AbilitySystemComponent/RpcGasAbilityComponent.h"
#include "RpcGasGaming/GasFramework/AttributeSet/RpcGasAttributeSet.h"
#include "RpcGasGaming/ProjectCore/Helpers/RpcGasHelpers.h"
#include "RpcGasGaming/RpcGasLibrary/RpcGasFormulaLibrary.h"

UDodgeCooldownMMC::UDodgeCooldownMMC()
{
	// 定义要捕获的"等级"属性
	MMC_ADD_CAPTURE(URpcGasAttributeSet,CreatureLevel,Source,false)
}

float UDodgeCooldownMMC::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	// 存放取出的属性值
	float CreatureLevel = 0.0f;
	// 统一的评估参数
	FAggregatorEvaluateParameters EvalParams;
	for (const FGameplayEffectAttributeCaptureDefinition& CaptureDef : RelevantAttributesToCapture)
	{
		// 判断当前是哪个属性，做不同处理
		if (CaptureDef.AttributeToCapture == URpcGasAttributeSet::GetCreatureLevelAttribute())
		{
			GetCapturedAttributeMagnitude(CaptureDef, Spec, EvalParams, CreatureLevel);
		}
	}
	float CD = URpcGasFormulaLibrary::CalculateDodgeCD(CreatureLevel);
	// 1. 获取Source（施法者）的Actor
	UAbilitySystemComponent* SourceASC = Spec.GetContext().GetInstigatorAbilitySystemComponent();
	// 2. 检查获取到的ASC是否有效
	if (IsValid(SourceASC))
	{
		URpcGasAbilityComponent* RpcGasAsc = Cast<URpcGasAbilityComponent>(SourceASC);
		if (RpcGasAsc)
		{
			//之后加入装备系统后，通过装备系统再减少冷却
		}
	}
	return CD;
}
