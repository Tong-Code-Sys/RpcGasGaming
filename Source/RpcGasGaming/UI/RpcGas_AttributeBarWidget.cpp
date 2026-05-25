// Fill out your copyright notice in the Description page of Project Settings.


#include "RpcGas_AttributeBarWidget.h"

#include "Components/ProgressBar.h"
#include "Components/SizeBox.h"
#include "RpcGasGaming/GasFramework/AttributeSet/RpcGasAttributeSet.h"

bool URpcGas_AttributeBarWidget::StatusBarMatches(const FStatusBarAttributes& BarValue) const
{
	return BarValue==AttributeBarType;
}

void URpcGas_AttributeBarWidget::OnAttributeChange(const FStatusBarAttributes& AttributeBarValue,const URpcGasAttributeSet* AttributeSet)
{
	//返回的是属性的当前值
	const float CurrentAttributeValue = AttributeBarValue.CurrentAttribute.GetNumericValue(AttributeSet);
	const float MaxAttributeValue = AttributeBarValue.MaxAttribute.GetNumericValue(AttributeSet);
	const float RegenAttributeValue = AttributeBarValue.RegenAttribute.GetNumericValue(AttributeSet);
	float NewPercent = (MaxAttributeValue > 0.0f) ? CurrentAttributeValue / MaxAttributeValue : 0.0f;
	
	ProgressBar_Current->SetPercent(NewPercent);
	if (NewPercent<ProgressBar_Buffer->GetPercent())
	{
		// 重设定时器（延迟 + 循环插值）
		GetWorld()->GetTimerManager().SetTimer(
			BufferTimerHandle,
			[this,NewPercent]()
			{
				float BufferPercent = ProgressBar_Buffer->GetPercent();
				if (BufferPercent - NewPercent <= BufferLerpSpeed)
				{
					// 距离小于一步，直接到位
					ProgressBar_Buffer->SetPercent(NewPercent);
					GetWorld()->GetTimerManager().ClearTimer(BufferTimerHandle);
				}
				else
				{
					BufferPercent -= BufferLerpSpeed;
					ProgressBar_Buffer->SetPercent(BufferPercent);
				}
			},
			0.016f, 
			true,
			0.f
		);
	}
	else
	{
		// 回血直接跳
		ProgressBar_Buffer->SetPercent(NewPercent);
	}
	BlueprintOnAttributeChange(CurrentAttributeValue,MaxAttributeValue);
}


void URpcGas_AttributeBarWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	ProgressBarSizeBox->SetWidthOverride(ProgressBarSizeBoxWidth);
	ProgressBarSizeBox->SetHeightOverride(ProgressBarSizeBoxHeight);
	ProgressBar_Background->SetWidgetStyle(BackgroundBarStyle);
	ProgressBar_Buffer->SetWidgetStyle(BufferBarStyle);
	ProgressBar_Current->SetWidgetStyle(CurrentBarStyle);
}
