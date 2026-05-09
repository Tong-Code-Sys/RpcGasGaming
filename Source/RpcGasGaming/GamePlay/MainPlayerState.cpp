// Fill out your copyright notice in the Description page of Project Settings.


#include "MainPlayerState.h"

#include "RpcGasGaming/Component/RpcGasAbilityComponent.h"

AMainPlayerState::AMainPlayerState()
{
	SetNetUpdateFrequency(100.f);
	AbilitySystemComponent=CreateDefaultSubobject<URpcGasAbilityComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
}

UAbilitySystemComponent* AMainPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}
