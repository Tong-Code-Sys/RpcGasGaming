// Fill out your copyright notice in the Description page of Project Settings.


#include "RpcGas_AttributeBarWidget.h"

#include "Components/ProgressBar.h"
#include "Components/SizeBox.h"
#include "RpcGasGaming/GasFramework/AttributeSet/RpcGasAttributeSet.h"


void URpcGas_AttributeBarWidget::NativePreConstruct()
{
    Super::NativePreConstruct();
    ProgressBarSizeBox->SetWidthOverride(ProgressBarSizeBoxWidth);
    ProgressBarSizeBox->SetHeightOverride(ProgressBarSizeBoxHeight);
    ProgressBar_Background->SetWidgetStyle(BackgroundBarStyle);
    ProgressBar_Buffer->SetWidgetStyle(BufferBarStyle);
    ProgressBar_Current->SetWidgetStyle(CurrentBarStyle);
}

bool URpcGas_AttributeBarWidget::StatusBarMatches(const FStatusBarAttributes& BarValue) const
{
	return BarValue==AttributeBarType;
}

void URpcGas_AttributeBarWidget::OnAttributeChange(const FStatusBarAttributes& AttributeBarValue,const URpcGasAttributeSet* AttributeSet)
{
    if (!AttributeSet) return;
    // 读取属性
	const float CurrentAttributeValue = AttributeBarValue.CurrentAttribute.GetNumericValue(AttributeSet);
	const float MaxAttributeValue = AttributeBarValue.MaxAttribute.GetNumericValue(AttributeSet);
	const float RegenAttributeValue = AttributeBarValue.RegenAttribute.GetNumericValue(AttributeSet);
	CurrentTargetPercent = MaxAttributeValue > KINDA_SMALL_NUMBER ? FMath::Clamp(CurrentAttributeValue / MaxAttributeValue, 0.0f, 1.0f) : 0.0f;
    // Current 条：掉血立即降，回血缓动升
    if (CurrentTargetPercent <= ProgressBar_Current->GetPercent())
    {
        UpdateBarImmediate(ProgressBar_Current, CurrentTargetPercent, CurrentTimerHandle);
    }
    else if (!GetWorld()->GetTimerManager().IsTimerActive(CurrentTimerHandle))
    {
        GetWorld()->GetTimerManager().SetTimer(CurrentTimerHandle, this, &URpcGas_AttributeBarWidget::CurrentBarLerp, 0.016f, true);
    }

    // Buffer 条：回血立即升，掉血缓动降
    if (ProgressBar_Buffer->GetPercent() <= ProgressBar_Current->GetPercent())
    {
        UpdateBarImmediate(ProgressBar_Buffer, ProgressBar_Current->GetPercent(), BufferTimerHandle);
    }
    else if (!GetWorld()->GetTimerManager().IsTimerActive(BufferTimerHandle))
    {
        GetWorld()->GetTimerManager().SetTimer(BufferTimerHandle, this, &URpcGas_AttributeBarWidget::BufferBarLerp, 0.016f, true);
    }
}

void URpcGas_AttributeBarWidget::UpdateBarImmediate(UProgressBar* Bar, float TargetPercent, FTimerHandle& TimerHandle)
{
    if (GetWorld()->GetTimerManager().IsTimerActive(TimerHandle))
    {
        GetWorld()->GetTimerManager().ClearTimer(TimerHandle);
    }
    Bar->SetPercent(TargetPercent);
}

void URpcGas_AttributeBarWidget::CurrentBarLerp()
{
    float Current = ProgressBar_Current->GetPercent();
    if (CurrentTargetPercent - Current <= ChangingLerpSpeed)
    {
        ProgressBar_Current->SetPercent(CurrentTargetPercent);
        GetWorld()->GetTimerManager().ClearTimer(CurrentTimerHandle);
    }
    else
    {
        ProgressBar_Current->SetPercent(Current + ChangingLerpSpeed);
    }
}

void URpcGas_AttributeBarWidget::BufferBarLerp()
{
    float Current = ProgressBar_Buffer->GetPercent();
    if (Current - CurrentTargetPercent <= ChangingLerpSpeed)
    {
        ProgressBar_Buffer->SetPercent(CurrentTargetPercent);
        GetWorld()->GetTimerManager().ClearTimer(BufferTimerHandle);
    }
    else
    {
        ProgressBar_Buffer->SetPercent(Current - ChangingLerpSpeed);
    }
}




