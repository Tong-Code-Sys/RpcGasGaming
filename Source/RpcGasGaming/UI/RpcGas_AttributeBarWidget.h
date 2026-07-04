// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RpcGasGaming/ProjectCore/UI/RpcGasWidgetData.h"
#include "RpcGas_AttributeBarWidget.generated.h"


struct FStatusBarAttributes;
class UProgressBar;
class USizeBox;
class URpcGasAttributeSet;
/**
 * 
 */
UCLASS()
class RPCGASGAMING_API URpcGas_AttributeBarWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	
	// 进度条整体尺寸
	UPROPERTY(EditAnywhere,Category="Attributes")
	int ProgressBarSizeBoxWidth=0;
	UPROPERTY(EditAnywhere,Category="Attributes")
	int ProgressBarSizeBoxHeight=0;
	// 进度条外层 SizeBox
	UPROPERTY(BlueprintReadOnly,meta=(BindWidget))
	USizeBox* ProgressBarSizeBox;
	//背景条
	UPROPERTY(BlueprintReadOnly,meta=(BindWidget))
	UProgressBar* ProgressBar_Background;
	UPROPERTY(EditAnywhere,Category="Attributes")
	FProgressBarStyle BackgroundBarStyle;
	//缓冲条
	UPROPERTY(BlueprintReadOnly,meta=(BindWidget))
	UProgressBar* ProgressBar_Buffer;
	UPROPERTY(EditAnywhere,Category="Attributes")
	FProgressBarStyle BufferBarStyle;
	//当前条
	UPROPERTY(BlueprintReadOnly,meta=(BindWidget))
	UProgressBar* ProgressBar_Current;
	UPROPERTY(EditAnywhere,Category="Attributes")
	FProgressBarStyle CurrentBarStyle;
	// Widget 构造阶段;用于同步 Size / Style 等纯视觉配置
	virtual void NativePreConstruct() override;
	// 此Widget对应的Attribute配置;用于匹配Current/Max/Regen Attribute
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Attributes")
	FStatusBarAttributes AttributeBarType;
	// 判断当前 Widget 是否绑定指定 Attribute 配置
	bool StatusBarMatches(const FStatusBarAttributes& BarValue) const;
	
	// ================================GAS -> UI Update================================ //

	// Attribute 数值变化时刷新 UI,由 WidgetComponent的GAS Delegate驱动
	void OnAttributeChange(const FStatusBarAttributes& AttributeBarValue,const URpcGasAttributeSet* AttributeSet);
	// 缓冲条更新的定时器
	UPROPERTY()
	FTimerHandle BufferTimerHandle;
	// 当前条更新的定时器
	UPROPERTY()
	FTimerHandle CurrentTimerHandle;
	// 当前条的百分比
	UPROPERTY(EditAnywhere,Category="Attributes")
	float CurrentTargetPercent = 0.f;
	// 缓冲条变化速率
	UPROPERTY(EditAnywhere,Category="Attributes")
	float ChangingLerpSpeed = 0.05f;
	// 立即同步进度条数值;不进行插值动画
	void UpdateBarImmediate(UProgressBar* Bar, float TargetPercent, FTimerHandle& TimerHandle);
	// 当前条插值更新
	UFUNCTION()
	void CurrentBarLerp();
	// 缓冲条插值更新
	UFUNCTION()
	void BufferBarLerp();
};
