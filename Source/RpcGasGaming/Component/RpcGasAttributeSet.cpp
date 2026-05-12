// Fill out your copyright notice in the Description page of Project Settings.


#include "RpcGasAttributeSet.h"
#include "Net/UnrealNetwork.h"

void URpcGasAttributeSet::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass,CurrentHealth,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass,MaxHealth,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass,CurrentMana,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass,MaxMana,COND_None,REPNOTIFY_Always);
	//开启网络复制
	DOREPLIFETIME(ThisClass,bAttributesInitialized);
}

void URpcGasAttributeSet::PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
	//服务器端触发（PostGameplayEffectExecute）
	//服务器上第一次有 任意 GE 执行并修改了这个 AttributeSet 的属性时（比如初始化 GE 给角色设置了初始生命值），bAttributesInitialized 从 false 变成 true
	//然后广播 OnAttributesInitialized 委托，通知其他系统"属性已经就绪了"
	if (!bAttributesInitialized)
	{
		bAttributesInitialized=true;
		OnAttributesInitialized.Broadcast();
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
	UE_LOG(LogTemp, Warning, TEXT("[Client] OnRep_CurrentHealth: OldBase=%f, NewBase=%f"), 
	OldValue.GetBaseValue(), CurrentHealth.GetBaseValue());
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet,CurrentHealth, OldValue);
}

void URpcGasAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet,MaxHealth, OldValue);
}

void URpcGasAttributeSet::OnRep_CurrentMana(const FGameplayAttributeData& OldValue)
{
	UE_LOG(LogTemp, Warning, TEXT("[Client] OnRep_CurrentMana: OldBase=%f, NewBase=%f"), 
	OldValue.GetBaseValue(), CurrentMana.GetBaseValue());
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet,CurrentMana, OldValue);
}

void URpcGasAttributeSet::OnRep_MaxMana(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URpcGasAttributeSet,MaxMana, OldValue);
}
