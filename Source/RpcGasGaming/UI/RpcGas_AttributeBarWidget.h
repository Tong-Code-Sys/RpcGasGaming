// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "Blueprint/UserWidget.h"
#include "RpcGasGaming/Combat/UITypes.h"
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
	//****************************//
	//FGameplayAttribute:指向 UAttributeSet 里的某个 FGameplayAttributeData
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Attributes")
	FStatusBarAttributes AttributeBarType;
	
	//将传入的属性对（Key=当前值属性, Value=最大值属性）与本控件的绑定属性进行完全比对。
	bool StatusBarMatches(const FStatusBarAttributes& BarValue) const;
	//当绑定的属性集发生属性变化时被调用，内部会根据传入的属性对匹配到对应的 UI 控件，并更新显示
	void OnAttributeChange(const FStatusBarAttributes& AttributeBarValue,const URpcGasAttributeSet* AttributeSet);
	//当属性值更新后调用的蓝图函数，其中设计表现逻辑
	UFUNCTION(BlueprintImplementableEvent)
	void BlueprintOnAttributeChange(float NewCurrentValue,float NewMaxValue);
	//缓冲条的定时器
	UPROPERTY()
	FTimerHandle BufferTimerHandle;
	UPROPERTY()
	FTimerHandle CurrentTimerHandle;
	//当前条的百分比
	UPROPERTY(EditAnywhere,Category="Attributes")
	float CurrentTargetPercent = 0.f;
	//缓冲条变化速率
	UPROPERTY(EditAnywhere,Category="Attributes")
	float BufferLerpSpeed = 0.05f;
	
	//****************************//
	UPROPERTY(EditAnywhere,Category="Attributes")
	int ProgressBarSizeBoxWidth=0;
	UPROPERTY(EditAnywhere,Category="Attributes")
	int ProgressBarSizeBoxHeight=0;
	
	// 尺寸控制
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
	//预构造
	virtual void NativePreConstruct() override;
};
