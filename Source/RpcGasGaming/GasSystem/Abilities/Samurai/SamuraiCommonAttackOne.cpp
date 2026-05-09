// Fill out your copyright notice in the Description page of Project Settings.


#include "SamuraiCommonAttackOne.h"
#include "Abilities/Tasks/AbilityTask_WaitInputPress.h"
#include "AbilitySystemComponent.h"
#include "RpcGasGaming/GasSystem/GamePlayTags/GasRpcTags.h"

void USamuraiCommonAttackOne::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                              const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                              const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}

void USamuraiCommonAttackOne::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	GetAbilitySystemComponentFromActorInfo()->RemoveLooseGameplayTag(GasRpcTags::GasRpcAbilities::Ability_ComboAttack_One);
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void USamuraiCommonAttackOne::OnAnimationEventReceived(FGameplayEventData Payload)
{
	Super::OnAnimationEventReceived(Payload);
}

void USamuraiCommonAttackOne::OnPreActivate(const FGameplayAbilitySpecHandle Handle,
                                         const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                         const FGameplayEventData* TriggerEventData)
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	ASC->AddLooseGameplayTag(GasRpcTags::GasRpcAbilities::Ability_ComboAttack_One);
}

FGameplayTag USamuraiCommonAttackOne::GetAnimationEventTag() const
{
	return Super::GetAnimationEventTag();
}


