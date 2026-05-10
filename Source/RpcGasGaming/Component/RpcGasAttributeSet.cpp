// Fill out your copyright notice in the Description page of Project Settings.


#include "RpcGasAttributeSet.h"
#include "Net/UnrealNetwork.h"

void URpcGasAttributeSet::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME_CONDITION_NOTIFY(URpcGasAttributeSet,CurrentHealth,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URpcGasAttributeSet,MaxHealth,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URpcGasAttributeSet,CurrentMana,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URpcGasAttributeSet,MaxMana,COND_None,REPNOTIFY_Always);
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
