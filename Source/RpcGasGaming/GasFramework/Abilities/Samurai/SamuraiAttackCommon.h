// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RpcGasGaming/GasFramework/Abilities/AbilityBase.h"
#include "SamuraiAttackCommon.generated.h"

/**
 * 
 */
UCLASS()
class RPCGASGAMING_API USamuraiAttackCommon : public UAbilityBase
{
	GENERATED_BODY()
protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	   const FGameplayAbilityActorInfo* ActorInfo, 
	   const FGameplayAbilityActivationInfo ActivationInfo, 
	   const FGameplayEventData* TriggerEventData) override;
};
