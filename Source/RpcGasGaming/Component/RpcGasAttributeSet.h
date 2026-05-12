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



DECLARE_DYNAMIC_MULTICAST_DELEGATE(FAttributesInitialized);
/**
 * 
 */
UCLASS()
class RPCGASGAMING_API URpcGasAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
public:
	//广播初始化属性已经初始化完成
	UPROPERTY(BlueprintAssignable)
	FAttributesInitialized OnAttributesInitialized;
	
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
	// Instant GameplayEffect 执行后回调（虚函数，按需重写）
	// - 当 瞬时(Instant)类 GE 修改了属性 的 BaseValue 之后，引擎会立刻调用此函数
	// - 仅 Instant GE 触发，持续性 GE（如周期 Tick / 无限时长）不会走这里
	// - 时机：属性值已经被修改完毕（木已成舟）
	// - 不能在此"拒绝"或"撤销"修改，只能基于结果做后续逻辑
	// - 核心用途：
	//   ① 钳制(Clamp)属性值 —— 如 Health = FMath::Clamp(Health, 0, MaxHealth)
	//   ② 处理死亡逻辑 —— 当 Health <= 0 时触发死亡流程
	//   ③ 触发额外事件 —— 伤害飘字、播放受击动画、激活带有特定 Tag 的技能
	//   ④ 高级伤害/治疗扩展 —— 过量伤害传递、过量治疗转护盾等
	// - 参数 FGameplayEffectModCallbackData 提供的关键信息：
	//   · EffectSpec       : 本次执行的 GE 规格（可获取等级、Context 等）
	//   · EvaluatedData    : 被修改属性的 量级(Magnitude) 和 标签(Tags)
	//   · Target           : GE 目标（即当前 AttributeSet 的 OwningActor）
	// - 典型示例：
	//   void UMyAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
	//   {
	//       Super::PostGameplayEffectExecute(Data);
	//       
	//       if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	//       {
	//           // 1. 钳制生命值
	//           SetHealth(FMath::Clamp(GetHealth(), 0.0f, GetMaxHealth()));
	//           
	//           // 2. 检查死亡
	//           if (GetHealth() <= 0.0f)
	//           {
	//               // 触发死亡逻辑...
	//           }
	//       }
	//   }
	// - 与 PostAttributeChange 的区别：
	//   · PostGameplayEffectExecute : 响应"一次 GE 执行"（知道伤害来源/量级）
	//   · PostAttributeChange       : 响应"属性值变化"（更新 UI、广播变化事件）
	//   · 典型链路：GE 执行 -> PostGameplayEffectExecute(钳制/死亡) -> 手动 Set 属性 -> PostAttributeChange(UI更新)
	// ==========================================
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;
	
	//是否初始属性已经成功初始化
	UPROPERTY(ReplicatedUsing = OnRep_AttributesInitialized)
	bool bAttributesInitialized = false;
	//是否成功初始化回调函数
	UFUNCTION()
	void OnRep_AttributesInitialized();
	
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
