// Fill out your copyright notice in the Description page of Project Settings.


#include "RpcGasAttributeSet.h"
#include "Net/UnrealNetwork.h"
#include "GameplayEffectExtension.h"
#include "RpcGasGaming/RpcGasLibrary/RpcGasFormulaLibrary.h"

void URpcGasAttributeSet::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	// 频繁变化的 Current 值 → Always
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, CurrentHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, CurrentMana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, CurrentStamina, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, CurrentFury, COND_None, REPNOTIFY_Always);
	// 偶尔变化的回复值 → OnChanged
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, HealthRegen, COND_None, REPNOTIFY_OnChanged);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, ManaRegen, COND_None, REPNOTIFY_OnChanged);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, StaminaRegen, COND_None, REPNOTIFY_OnChanged);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, FuryDecay, COND_None, REPNOTIFY_OnChanged);
	// Max 值、主属性、战斗属性 → OnChanged
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, MaxHealth, COND_None, REPNOTIFY_OnChanged);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, MaxMana, COND_None, REPNOTIFY_OnChanged);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, MaxStamina, COND_None, REPNOTIFY_OnChanged);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, MaxFury, COND_None, REPNOTIFY_OnChanged);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, Strength, COND_None, REPNOTIFY_OnChanged);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, Agility, COND_None, REPNOTIFY_OnChanged);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, Intelligence, COND_None, REPNOTIFY_OnChanged);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, Armor, COND_None, REPNOTIFY_OnChanged);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, MagicResist, COND_None, REPNOTIFY_OnChanged);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, CreatureLevel, COND_None, REPNOTIFY_OnChanged);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, CooldownReduction_Equipment, COND_None, REPNOTIFY_OnChanged);
	//开启网络复制
	DOREPLIFETIME(ThisClass,bAttributesInitialized);
}

void URpcGasAttributeSet::PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
	// 血量钳制
	if (Data.EvaluatedData.Attribute == GetCurrentHealthAttribute())
	{
		const float RawDelta = Data.EvaluatedData.Magnitude;

		SetCurrentHealth(FMath::Clamp(GetCurrentHealth(), 0.f, GetMaxHealth()));

		if (RawDelta < 0.f)
		{
			const float Damage = -RawDelta;

			ECalculateDirection HitDirection = ECalculateDirection::Forward;
			AActor* InstigatorActor = nullptr;

			const FGameplayEffectContextHandle& ContextHandle = Data.EffectSpec.GetContext();

			if (const FGameplayEffectContext* Context = ContextHandle.Get())
			{
				InstigatorActor = Context->GetInstigator();
				UE_LOG(LogTemp,Error,TEXT("%s"),*Context->GetInstigator()->GetName())
			}

			if (const FRpcGasGameplayEffectContext* RpcContext =
				static_cast<const FRpcGasGameplayEffectContext*>(ContextHandle.Get()))
			{
				HitDirection = RpcContext->HitDirection;
				UE_LOG(LogTemp,Error,TEXT("%d"),(int)HitDirection)
			}

			if (GetCurrentHealth() <= 0.f)
			{
				OnDeath.Broadcast(Damage, HitDirection, InstigatorActor);
				return;
			}

			OnDamageTaken.Broadcast(Damage, HitDirection, InstigatorActor);
		}
	}
	// 体力钳制
	else if (Data.EvaluatedData.Attribute == GetCurrentStaminaAttribute())
	{
		SetCurrentStamina(FMath::Clamp(GetCurrentStamina(), 0.0f, GetMaxStamina()));
	}
	// 蓝量钳制
	else if (Data.EvaluatedData.Attribute == GetCurrentManaAttribute())
	{
		SetCurrentMana(FMath::Clamp(GetCurrentMana(), 0.0f, GetMaxMana()));
	}
	// 怒气钳制
	else if (Data.EvaluatedData.Attribute == GetCurrentFuryAttribute())
	{
		SetCurrentFury(FMath::Clamp(GetCurrentFury(), 0.0f, GetMaxFury()));
	}
}

void URpcGasAttributeSet::OnRep_AttributesInitialized()
{
	//客户端收到同步（OnRep_AttributesInitialized）
	//在 GetLifetimeReplicatedProps 里注册了 bAttributesInitialized，它的值会从服务器同步到客户端
	//当客户端收到这个标记变为 true 时，OnRep_AttributesInitialized 被自动调用
	//此时客户端再广播 OnAttributesInitialized，通知客户端侧的订阅者"属性同步完毕，可以安全读取了"
	if (bAttributesInitialized)
	{
		OnAttributesInitialized.Broadcast();
	}
}

void URpcGasAttributeSet::OnRep_CurrentHealth(const FGameplayAttributeData& OldValue)
{
	//通知属性聚合器：告诉 AbilitySystemComponent 这个属性的 BaseValue 已经更新，需要重新计算 CurrentValue。
	//广播属性变化委托：触发 OnAttributeChanged 等委托，UI 系统和蓝图可以收到通知并更新显示。
	//保存旧值：记录旧值，供任何需要比较新旧值的逻辑使用。
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet,CurrentHealth, OldValue);
}

void URpcGasAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet,MaxHealth, OldValue);
}

void URpcGasAttributeSet::OnRep_HealthRegen(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet,HealthRegen, OldValue);
	
}

void URpcGasAttributeSet::OnRep_CurrentMana(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet,CurrentMana, OldValue);
}

void URpcGasAttributeSet::OnRep_MaxMana(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet,MaxMana, OldValue);
}

void URpcGasAttributeSet::OnRep_ManaRegen(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet,ManaRegen, OldValue);
}

void URpcGasAttributeSet::OnRep_CurrentFury(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet, CurrentFury, OldValue);
}

void URpcGasAttributeSet::OnRep_MaxFury(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet, MaxFury, OldValue);
}

void URpcGasAttributeSet::OnRep_FuryDecay(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet, FuryDecay, OldValue);
}

void URpcGasAttributeSet::OnRep_CurrentStamina(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet,CurrentStamina, OldValue);
}

void URpcGasAttributeSet::OnRep_MaxStamina(const FGameplayAttributeData& OldValue)
{	
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet,MaxStamina, OldValue);
}

void URpcGasAttributeSet::OnRep_StaminaRegen(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet,StaminaRegen, OldValue);
}

void URpcGasAttributeSet::OnRep_Strength(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet,Strength, OldValue);
}

void URpcGasAttributeSet::OnRep_Agility(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet,Agility, OldValue);
}

void URpcGasAttributeSet::OnRep_Intelligence(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet,Intelligence, OldValue);
}

void URpcGasAttributeSet::OnRep_Armor(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet,Armor, OldValue);
}

void URpcGasAttributeSet::OnRep_MagicResist(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet,MagicResist, OldValue);
}

void URpcGasAttributeSet::OnRep_CreatureLevel(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet,CreatureLevel, OldValue);
}

void URpcGasAttributeSet::OnRep_CooldownReduction_Equipment(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet,CooldownReduction_Equipment, OldValue);
}
