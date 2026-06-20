// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"
#include "RpcGasGaming/GasCore/Information/CombatInformation.h"
#include "RpcGasAttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS_BASIC(ClassName, PropertyName) \
   GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
   GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
   GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
   GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)




//属性集初始化
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FAttributesInitialized);
//死亡广播
DECLARE_MULTICAST_DELEGATE_ThreeParams(
	FOnDeathSignature,
	float,                 // Damage
	ECalculateDirection,   // HitDirection
	AActor*                // InstigatorActor
);                
//收击广播
DECLARE_MULTICAST_DELEGATE_ThreeParams(
	FOnDamageTakenSignature,
	float,                 // Damage
	ECalculateDirection,   // HitDirection
	AActor*                // InstigatorActor
);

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
	//广播受到伤害
	FOnDamageTakenSignature OnDamageTaken;
	//广播死亡
	FOnDeathSignature OnDeath;
	// 属性定义
	// ==========================================
	// - BlueprintReadOnly：蓝图只读，防止直接修改，必须通过GAS的GE来改
	// - ReplicatedUsing：当服务器同步该属性到客户端时，自动调用OnRep_AttributeName函数
	// - 注意：只同步BaseValue，CurrentValue由客户端本地聚合器根据Modifier(网络同步的GE影响)重算
	// ==========================================
	UPROPERTY(BlueprintReadOnly,ReplicatedUsing = OnRep_CurrentHealth,meta = (DisplayName = "生命值"))
	FGameplayAttributeData CurrentHealth;
	UPROPERTY(BlueprintReadOnly,ReplicatedUsing = OnRep_MaxHealth,meta = (DisplayName = "最大生命值"))
	FGameplayAttributeData MaxHealth;
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_HealthRegen, meta = (DisplayName = "生命回复"))
	FGameplayAttributeData HealthRegen;  
	
	UPROPERTY(BlueprintReadOnly,ReplicatedUsing = OnRep_CurrentMana,meta = (DisplayName = "法力值"))
	FGameplayAttributeData CurrentMana;
	UPROPERTY(BlueprintReadOnly,ReplicatedUsing = OnRep_MaxMana,meta = (DisplayName = "最大法力值"))
	FGameplayAttributeData MaxMana;
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_ManaRegen, meta = (DisplayName = "法力回复"))
	FGameplayAttributeData ManaRegen;
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CurrentFury, meta = (DisplayName = "怒气值"))
	FGameplayAttributeData CurrentFury;
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxFury, meta = (DisplayName = "最大怒气值"))
	FGameplayAttributeData MaxFury;
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_FuryDecay, meta = (DisplayName = "怒气衰减"))
	FGameplayAttributeData FuryDecay;
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CurrentStamina, meta = (DisplayName = "体力值"))
	FGameplayAttributeData CurrentStamina;
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxStamina, meta = (DisplayName = "最大体力值"))
	FGameplayAttributeData MaxStamina;
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_StaminaRegen, meta = (DisplayName = "体力回复"))
	FGameplayAttributeData StaminaRegen;
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Strength, meta = (DisplayName = "力量"))
	FGameplayAttributeData Strength;
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Agility, meta = (DisplayName = "敏捷"))
	FGameplayAttributeData Agility;
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Intelligence, meta = (DisplayName = "智力"))
	FGameplayAttributeData Intelligence;
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Armor, meta = (DisplayName = "护甲"))
	FGameplayAttributeData Armor;
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MagicResist, meta = (DisplayName = "魔法抗性"))
	FGameplayAttributeData MagicResist; 
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CreatureLevel, meta = (DisplayName = "等级"))
	FGameplayAttributeData CreatureLevel;
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CooldownReduction_Equipment, meta = (DisplayName = "装备减免的冷却"))
	FGameplayAttributeData CooldownReduction_Equipment;
	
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
	// Instant GE 执行后回调
	// - 时机：属性 BaseValue 已被修改后立刻调用（仅 Instant GE）
	// - 用途：钳制属性值、处理死亡、触发受击特效
	// - 注意：不能撤销修改，只能基于结果做后续处理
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
	//服务器：BaseValue 变化
    //↓
    //网络同步到客户端
    //↓
    //客户端收到新 BaseValue → 写入属性
    //↓
    //OnRep 回调触发 → GAMEPLAYATTRIBUTE_REPNOTIFY 宏
    //↓
    //通知聚合器："BaseValue 变了，重新算 CurrentValue"
    //↓
    //聚合器读取 BaseValue + 所有 Modifier → 算出新的 CurrentValue
    //↓
    //触发属性变化委托 → UI 更新
	UFUNCTION()
	void OnRep_CurrentHealth(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	void OnRep_HealthRegen(const FGameplayAttributeData& OldValue);
	
	UFUNCTION()
	void OnRep_CurrentMana(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	void OnRep_MaxMana(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	void OnRep_ManaRegen(const FGameplayAttributeData& OldValue);
	
	UFUNCTION()
	void OnRep_CurrentFury(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	void OnRep_MaxFury(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	void OnRep_FuryDecay(const FGameplayAttributeData& OldValue);
	
	UFUNCTION()
	void OnRep_CurrentStamina(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	void OnRep_MaxStamina(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	void OnRep_StaminaRegen(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_Strength(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	void OnRep_Agility(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	void OnRep_Intelligence(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_Armor(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	void OnRep_MagicResist(const FGameplayAttributeData& OldValue);
	
	UFUNCTION()
	void OnRep_CreatureLevel(const FGameplayAttributeData& OldValue);
	
	UFUNCTION()
	void OnRep_CooldownReduction_Equipment(const FGameplayAttributeData& OldValue);
	
	// ==========================================
	// 自动生成Getter/Setter/Initter四个基础函数：
	// - GetAttributeName()          获取当前值
	// - SetAttributeName(float)     设置当前值（仅改CurrentValue，会被GE覆盖）
	// - InitAttributeName(float)    初始化BaseValue和CurrentValue（只用一次）
	// - GetAttributeNameAttribute() 返回FGameplayAttribute元数据（GAS内部用）
	// ==========================================
	ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet,CurrentHealth)
	ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet,MaxHealth)
	ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet, HealthRegen)
	ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet,CurrentMana)
	ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet,MaxMana)
	ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet, ManaRegen)
	ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet, CurrentStamina)
	ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet, MaxStamina)
	ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet, StaminaRegen)
	ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet, CurrentFury)
    ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet, MaxFury)
	ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet, FuryDecay)
	
	ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet, Strength)
	ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet, Agility)
	ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet, Intelligence)
	
	ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet, Armor)
	ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet, MagicResist)
	ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet, CreatureLevel)
	ATTRIBUTE_ACCESSORS_BASIC(URpcGasAttributeSet, CooldownReduction_Equipment)
};
