// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"
#include "RpcGasAttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS_BASIC(ClassName, PropertyName) \
   GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
   GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
   GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
   GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

/**
 * 
 */
UCLASS()
class RPCGASGAMING_API URpcGasAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
public:
	// ==========================================
	// 属性定义
	// - BlueprintReadOnly：蓝图只读，防止直接修改，必须通过GAS的GE来改
	// - ReplicatedUsing：当服务器同步该属性到客户端时，自动调用OnRep_AttributeName函数
	// - 注意：只同步BaseValue，CurrentValue由客户端本地聚合器根据Modifier(网络同步的GE影响)重算
	// ==========================================
	UPROPERTY(BlueprintReadOnly,ReplicatedUsing = OnRep_CurrentHealth)
	FGameplayAttributeData CurrentHealth;
	UPROPERTY(BlueprintReadOnly,ReplicatedUsing = OnRep_MaxHealth)
	FGameplayAttributeData MaxHealth;
	UPROPERTY(BlueprintReadOnly,ReplicatedUsing = OnRep_CurrentMana)
	FGameplayAttributeData CurrentMana;
	UPROPERTY(BlueprintReadOnly,ReplicatedUsing = OnRep_MaxMana)
	FGameplayAttributeData MaxMana;
	// ==========================================
	// 网络同步注册函数（必须重写）
	// - 告诉UE：“AttributeName属性需要网络同步”
	// - DOREPLIFETIME_CONDITION_NOTIFY 的参数：
	//   - COND_None：无条件同步给所有客户端
	//   - 其他条件：COND_OwnerOnly / COND_SkipOwner / COND_InitialOnly 等
	//   - REPNOTIFY_OnChanged：值真的变了才触发 OnRep（推荐，省性能）
	// ==========================================
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	// ==========================================
	// 网络同步回调函数（仅客户端执行）
	// - OldValue：客户端收到同步前的本地旧值（可能是预测值）
	// - 函数体内调用GAMEPLAY ATTRIBUTE_REP NOTIFY宏，
	// - 把新旧值交给 GAS 进行：预测对账 / 聚合器重算 / 代理广播
	// - 服务器永远不会执行这个函数
	// ==========================================
	UFUNCTION()
	void OnRep_CurrentHealth(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	void OnRep_CurrentMana(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	void OnRep_MaxMana(const FGameplayAttributeData& OldValue);
	// ==========================================
	// 自动生成Getter/Setter/Initter四个基础函数：
	// - GetAttributeName()          获取当前值
	// - SetAttributeName(float)     设置当前值（仅改CurrentValue，会被GE覆盖）
	// - InitAttributeName(float)    初始化BaseValue和CurrentValue（只用一次）
	// - GetAttributeNameAttribute() 返回FGameplayAttribute元数据（GAS内部用）
	// ==========================================
	ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet,CurrentHealth)
	ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet,MaxHealth)
	ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet,CurrentMana)
	ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet,MaxMana)
};
