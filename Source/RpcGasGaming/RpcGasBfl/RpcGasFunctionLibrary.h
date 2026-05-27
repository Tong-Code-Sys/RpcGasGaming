// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "RpcGasFunctionLibrary.generated.h"

/**
 * 定义一个MMC构造函数中的属性捕获，自动添加到 RelevantAttributesToCapture 数组
 * @param ClassName - 属性集类名
 * @param AttributeName - 属性名
 * @param CaptureSource - 捕获源 (Source 或 Target)
 */
#define MMC_CAPTURE_ATTRIBUTE(ClassName,AttributeName,CaptureSource,bSnapShot)\
	{\
         FGameplayEffectAttributeCaptureDefinition CaptureDef;\
         CaptureDef.AttributeToCapture = ClassName::Get##AttributeName##Attribute();\
         CaptureDef.AttributeSource = EGameplayEffectAttributeCaptureSource::CaptureSource;\
         CaptureDef.bSnapshot = bSnapShot;\
         RelevantAttributesToCapture.Add(CaptureDef);\
    }

class UAbilitySystemComponent;


UCLASS()
class RPCGASGAMING_API URpcGasFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	// ===== 躲避消耗体力公式计算 =====
	static float CalculateDodgeCost(float CreatureLevel, float Agility);
	// ===== 躲避技能CD公式计算 =====
	static float CalculateDodgeCD(float CreatureLevel);
};
