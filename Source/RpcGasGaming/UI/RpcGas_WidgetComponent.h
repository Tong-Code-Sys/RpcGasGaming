// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Components/WidgetComponent.h"
#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "RpcGas_WidgetComponent.generated.h"


class URpcGas_AttributeBarWidget;
struct FStatusBarAttributes;
class UAttributeSet;
class URpcGasAttributeSet;
class URpcGasAbilityComponent;
class ACreatureBase;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RPCGASGAMING_API URpcGas_WidgetComponent : public UWidgetComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	URpcGas_WidgetComponent();
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	//单个需要绑定的属性
	UPROPERTY(EditAnywhere)
	TArray<FGameplayAttribute> SingleBindAttribute;
	//进度条类属性，在蓝图编辑器中可以选择属性来绑定UI
	UPROPERTY(EditAnywhere)
	TArray<FStatusBarAttributes> AttributesProgressBars;

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	
private:
	//绑定Widget的Pawn
	TWeakObjectPtr <ACreatureBase> CreatureBase;
	//Pawn上的ASC
	TWeakObjectPtr <URpcGasAbilityComponent> RpcGasAbilityComponent;
	//Pawn上的Attribute
	TWeakObjectPtr <URpcGasAttributeSet> RpcGasAttributeSet;
	
	
	//初始化弱指针Pawn、ASC、Attribute(不影响生命周期)
	void InitAbilitySystemData();
	//返回是否绑定的Pawn、ASC、Attribute初始化成功
	bool IsAscInitialized() const;
	//绑定的Pawn、ASC、Attribute初始化没成功时绑定的函数
	UFUNCTION()
	void OnAscInitialized(UAbilitySystemComponent* ASC,UAttributeSet* AS);
	//确定AttributeSet是否成功赋予初始属性
	UFUNCTION()
	void InitializeAttributeDelegate();
	//当AttributeSet是否成功赋予初始属性
	UFUNCTION()
	void BindToAttributeChanges();
	void BindWidgetToAttributeBarChanges(URpcGas_AttributeBarWidget* AttributeBarWidget,const FStatusBarAttributes& AttributeBar) const;
};
