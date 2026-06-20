// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Components/WidgetComponent.h"
#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "RpcGas_WidgetComponent.generated.h"


//事件驱动UI,GAS Delegate,UI桥接层,ASC延迟初始化,弱引用意识

enum class ECalculateDirection : uint8;
class URpcGas_AttributeBarWidget;
struct FStatusBarAttributes;
class UAttributeSet;
class URpcGasAttributeSet;
class URpcGasAbilityComponent;
class ACreatureBase;



// GameplayAttribute Delegate 绑定记录;用于在EndPlay时正确找到对应Delegate并解绑
USTRUCT()
struct FAttributeDelegateBinding
{
	GENERATED_BODY()
	// Delegate 所属 Attribute
	FGameplayAttribute Attribute;
	// Delegate 注册后返回的句柄
	FDelegateHandle Handle;
};



UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RPCGASGAMING_API URpcGas_WidgetComponent : public UWidgetComponent
{
	GENERATED_BODY()

public:
	// WidgetComponent默认配置
	URpcGas_WidgetComponent();
	
protected:
	// Actor 生命周期开始时初始化 UI 与 ASC 绑定
	virtual void BeginPlay() override;
	// 单值型 Attribute 绑定（例如 Level / EXP / AttackPower）// 预留给文本、数字类 UI 使用
	UPROPERTY(EditAnywhere)
	TArray<FGameplayAttribute> SingleBindAttribute;
	// 进度条类 Attribute 绑定配置// 在蓝图中指定 Current / Max / Regen 对应关系
	UPROPERTY(EditAnywhere)
	TArray<FStatusBarAttributes> AttributesProgressBars;

public:
	// WidgetComponent自身渲染依赖 Tick// Gameplay不在Tick中更新 UI（事件驱动）
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	
private:
	// Widget 所属Creature,不持有生命周期，仅作为访问入口
	TWeakObjectPtr <ACreatureBase> CreatureBase;
	// Creature 上的 ASC,用于监听 GameplayAttribute 变化
	TWeakObjectPtr <URpcGasAbilityComponent> RpcGasAbilityComponent;
	// Creature 上的 AttributeSet,用于读取当前 Attribute 数据
	TWeakObjectPtr <URpcGasAttributeSet> RpcGasAttributeSet;
	
	
	// 初始化ASC / AttributeSet / Creature 引用；因为BeginPlay后可能存在ASC延迟初始化
	void InitAbilitySystemData();
	// ASC 与 AttributeSet 是否已经可用
	bool IsAbilitySystemReady() const;
	// ASC初始化完成后的回调；处理 Pawn延迟创建ASC的情况
	UFUNCTION()
	void OnAscInitialized(UAbilitySystemComponent* ASC,UAttributeSet* AS);
	// 等待 Attribute初始属性的GameplayEffect生效；确保UI第一次读取时数据有效
	UFUNCTION()
	void InitializeAttributeDelegate();
	// 为UI建立GameplayAttribute监听；将ASC Delegate与Widget进行桥接
	UFUNCTION()
	void BindToAttributeChanges();
	// 绑定单个进度条Widget的属性更新
	void BindWidgetToAttributeBarChanges(URpcGas_AttributeBarWidget* AttributeBarWidget,const FStatusBarAttributes& AttributeBar);
	// 注册 GameplayAttribute 变化 Delegate;Attribute 改变时自动刷新对应 UI
	void BindAttributeDelegate(const FGameplayAttribute& Attribute,TWeakObjectPtr<URpcGas_AttributeBarWidget> WeakWidget,const FStatusBarAttributes& AttributeBar);
	// WidgetComponent生命周期结束时清理Delegate;防止ASC回调悬空对象
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	// 所有Attribute Delegate的句柄缓存,用于EndPlay时统一解绑
	TArray<FAttributeDelegateBinding>AttributeDelegateHandles;
public:
	void HandleDeathWidget();
};
