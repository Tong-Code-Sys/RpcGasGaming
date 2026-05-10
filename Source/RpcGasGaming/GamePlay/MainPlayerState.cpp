// Fill out your copyright notice in the Description page of Project Settings.


#include "MainPlayerState.h"

#include "RpcGasGaming/Component/RpcGasAbilityComponent.h"
#include "RpcGasGaming/Component/RpcGasAttributeSet.h"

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
