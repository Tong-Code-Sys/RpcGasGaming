#pragma once

#include "CoreMinimal.h"


/**
 * 定义一个MMC构造函数中的属性捕获，自动添加到 RelevantAttributesToCapture 数组
 * @param ClassName - 属性集类名
 * @param AttributeName - 属性名
 * @param CaptureSource - 捕获源 (Source 或 Target)
 */
#define MMC_ADD_CAPTURE(ClassName,AttributeName,CaptureSource,bSnapShot)\
{\
FGameplayEffectAttributeCaptureDefinition CaptureDef;\
CaptureDef.AttributeToCapture = ClassName::Get##AttributeName##Attribute();\
CaptureDef.AttributeSource = EGameplayEffectAttributeCaptureSource::CaptureSource;\
CaptureDef.bSnapshot = bSnapShot;\
RelevantAttributesToCapture.Add(CaptureDef);\
}
