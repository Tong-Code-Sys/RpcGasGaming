// Fill out your copyright notice in the Description page of Project Settings.


#include "DodgeCooldown.h"
#include "AbilitySystemGlobals.h"
#include "RpcGasGaming/GasFramework/AbilitySystemComponent/RpcGasAbilityComponent.h"
#include "RpcGasGaming/GasFramework/AttributeSet/RpcGasAttributeSet.h"

UDodgeCooldown::UDodgeCooldown()
{
	// 定义要捕获的"等级"属性
	FGameplayEffectAttributeCaptureDefinition LevelCapture;
	LevelCapture.AttributeToCapture = URpcGasAttributeSet::GetCreatureLevelAttribute(); // 你的敏捷属性
	LevelCapture.AttributeSource = EGameplayEffectAttributeCaptureSource::Source; // 目标（技能释放者自身）
	LevelCapture.bSnapshot = false; // 一般不快照，取实时值
	RelevantAttributesToCapture.Add(LevelCapture);
}

float UDodgeCooldown::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	float BaseDuration = 10.0f;  // 之后可以修改为从DataTable 获取
	float DodgeEquipReduction = 0.0f;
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
	return BaseDuration;
}
