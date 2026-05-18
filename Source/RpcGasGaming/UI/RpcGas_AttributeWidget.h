// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "Blueprint/UserWidget.h"
#include "RpcGas_AttributeWidget.generated.h"


class URpcGasAttributeSet;
/**
 * 
 */
UCLASS()
class RPCGASGAMING_API URpcGas_AttributeWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	//FGameplayAttribute:指向 UAttributeSet 里的某个 FGameplayAttributeData
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Attributes")
	FGameplayAttribute CurrentAttribute;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Attributes")
	FGameplayAttribute MaxAttribute;
	
	//将传入的属性对（Key=当前值属性, Value=最大值属性）与本控件的绑定属性进行完全比对。
	bool MatchesAttributes(const TTuple<FGameplayAttribute,FGameplayAttribute>& Pair) const;
	//当绑定的属性集发生属性变化时被调用，内部会根据传入的属性对匹配到对应的 UI 控件，并更新显示
	void OnAttributeChange(const TTuple<FGameplayAttribute,FGameplayAttribute>& Pair,URpcGasAttributeSet* AttributeSet);
	//当属性值更新后调用的蓝图函数，其中设计表现逻辑
	UFUNCTION(BlueprintImplementableEvent)
	void BlueprintOnAttributeChange(float NewCurrentValue,float NewMaxValue);
};
