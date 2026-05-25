// Fill out your copyright notice in the Description page of Project Settings.


#include "MainPlayerState.h"

#include "AbilitySystemComponent.h"
#include "RpcGasGaming/GasFramework/AbilitySystemComponent/RpcGasAbilityComponent.h"
#include "RpcGasGaming/GasFramework/AttributeSet/RpcGasAttributeSet.h"


AMainPlayerState::AMainPlayerState()
{
	SetNetUpdateFrequency(100.f);
	AbilitySystemComponent=CreateDefaultSubobject<URpcGasAbilityComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	RpcGasAttributeSet=CreateDefaultSubobject<URpcGasAttributeSet>("RpcGasAttributeSet");
}

UAbilitySystemComponent* AMainPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}
