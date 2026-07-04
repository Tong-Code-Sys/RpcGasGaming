// Fill out your copyright notice in the Description page of Project Settings.


#include "MainPlayerState.h"

#include "AbilitySystemComponent.h"
#include "RpcGasGaming/GasFramework/AbilitySystemComponent/RpcGasAbilityComponent.h"
#include "RpcGasGaming/GasFramework/AttributeSet/RpcGasAttributeSet.h"


AMainPlayerState::AMainPlayerState()
{
	// 设置网络更新频率为 100Hz，确保该 Actor 每秒向客户端同步 100 次状态
	SetNetUpdateFrequency(100.f);
	RpcGasAttributeSet=CreateDefaultSubobject<URpcGasAttributeSet>("RpcGasAttributeSet");
	AbilitySystemComponent=CreateDefaultSubobject<URpcGasAbilityComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
}

UAbilitySystemComponent* AMainPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}
