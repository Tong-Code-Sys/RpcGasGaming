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
    if (!AttributeSet)
    {
        return;
    }
    // 读取属性
	const float CurrentAttributeValue = AttributeBarValue.CurrentAttribute.GetNumericValue(AttributeSet);
	const float MaxAttributeValue = AttributeBarValue.MaxAttribute.GetNumericValue(AttributeSet);
	const float RegenAttributeValue = AttributeBarValue.RegenAttribute.GetNumericValue(AttributeSet);
	CurrentTargetPercent = (MaxAttributeValue > KINDA_SMALL_NUMBER) ? CurrentAttributeValue / MaxAttributeValue : 0.0f;
	CurrentTargetPercent = FMath::Clamp(CurrentTargetPercent, 0.0f, 1.0f);
	float CurrentPercent = ProgressBar_Current->GetPercent();
    float BufferPercent = ProgressBar_Buffer->GetPercent();
    // === Current 条：立即降，缓动升 ===
    if (CurrentTargetPercent <= CurrentPercent)
    {
        // 掉血：清理上升计时器，立即更新
        if (GetWorld()->GetTimerManager().IsTimerActive(CurrentTimerHandle))
        {
            GetWorld()->GetTimerManager().ClearTimer(CurrentTimerHandle);
        }
        ProgressBar_Current->SetPercent(CurrentTargetPercent);
    }
    else
    {
        // 回血：仅在计时器未激活时才创建新的
        if (!GetWorld()->GetTimerManager().IsTimerActive(CurrentTimerHandle))
        {
            GetWorld()->GetTimerManager().SetTimer(
                CurrentTimerHandle,
                [this]()
                {
                    float CurrentPct = ProgressBar_Current->GetPercent();
                    // 目标可能已变化，重新获取
                    if (CurrentTargetPercent - CurrentPct <= BufferLerpSpeed)
                    {
                        ProgressBar_Current->SetPercent(CurrentTargetPercent);
                        GetWorld()->GetTimerManager().ClearTimer(CurrentTimerHandle);
                    }
                    else
                    {
                        ProgressBar_Current->SetPercent(CurrentPct + BufferLerpSpeed);
                    }
                },
                0.016f, true, 0.f
            );
        }
    }
    // === Buffer 条：立即升，缓动降 ===
    if (ProgressBar_Buffer->GetPercent() <= ProgressBar_Current->GetPercent())
    {
        // 回血或不变：清理下降计时器，立即更新
        if (GetWorld()->GetTimerManager().IsTimerActive(BufferTimerHandle))
        {
            GetWorld()->GetTimerManager().ClearTimer(BufferTimerHandle);
        }
        ProgressBar_Buffer->SetPercent(ProgressBar_Current->GetPercent());
    }
    else
    {
        // 掉血：仅在计时器未激活时才创建新的
        if (!GetWorld()->GetTimerManager().IsTimerActive(BufferTimerHandle))
        {
            GetWorld()->GetTimerManager().SetTimer(
                BufferTimerHandle,
                [this]()
                {
                    float BufferPct = ProgressBar_Buffer->GetPercent();
                    
                    if (BufferPct - CurrentTargetPercent <= BufferLerpSpeed)
                    {
                        ProgressBar_Buffer->SetPercent(CurrentTargetPercent);
                        GetWorld()->GetTimerManager().ClearTimer(BufferTimerHandle);
                    }
                    else
                    {
                        ProgressBar_Buffer->SetPercent(BufferPct - BufferLerpSpeed);
                    }
                },
                0.016f, true, 0.f
            );
        }
    }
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
