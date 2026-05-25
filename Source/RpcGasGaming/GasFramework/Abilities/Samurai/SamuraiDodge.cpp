// Fill out your copyright notice in the Description page of Project Settings.


#include "SamuraiDodge.h"
#include "AbilitySystemComponent.h"
#include "RpcGasGaming/GasFramework/GamePlayTags/GasRpcTags.h"

void USamuraiDodge::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                                    const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	PlayMontageAndBind(AbilityMontage,NAME_None,1.f);
}

