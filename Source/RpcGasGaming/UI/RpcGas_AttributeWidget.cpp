// Fill out your copyright notice in the Description page of Project Settings.


#include "RpcGas_AttributeWidget.h"
#include "RpcGasGaming/Component/RpcGasAttributeSet.h"

bool URpcGas_AttributeWidget::MatchesAttributes(const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair) const
{
	return CurrentAttribute==Pair.Key&&MaxAttribute==Pair.Value;
}

void URpcGas_AttributeWidget::OnAttributeChange(const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair,
	URpcGasAttributeSet* AttributeSet)
{
	//返回的是属性的当前值
	const float CurrentAttributeValue = Pair.Key.GetNumericValue(AttributeSet);
	const float MaxAttributeValue = Pair.Value.GetNumericValue(AttributeSet);
	BlueprintOnAttributeChange(CurrentAttributeValue,MaxAttributeValue);
}
