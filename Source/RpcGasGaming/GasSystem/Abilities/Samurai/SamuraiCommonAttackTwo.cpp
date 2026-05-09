// Fill out your copyright notice in the Description page of Project Settings.


#include "SamuraiCommonAttackTwo.h"

#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_WaitInputPress.h"
#include "RpcGasGaming/GasSystem/GamePlayTags/GasRpcTags.h"

void USamuraiCommonAttackTwo::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                              const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                              const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}

void USamuraiCommonAttackTwo::EndAbility(const FGameplayAbilitySpecHandle Handle,
                                         const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                         bool bReplicateEndAbility, bool bWasCancelled)
{
	GetAbilitySystemComponentFromActorInfo()->RemoveLooseGameplayTag(GasRpcTags::GasRpcAbilities::Ability_ComboAttack_Two);
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void USamuraiCommonAttackTwo::OnAnimationEventReceived(FGameplayEventData Payload)
{
	Super::OnAnimationEventReceived(Payload);
}

void USamuraiCommonAttackTwo::OnPreActivate(const FGameplayAbilitySpecHandle Handle,
                                            const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                            const FGameplayEventData* TriggerEventData)
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	ASC->AddLooseGameplayTag(GasRpcTags::GasRpcAbilities::Ability_ComboAttack_Two);
}

FGameplayTag USamuraiCommonAttackTwo::GetAnimationEventTag() const
{
	return Super::GetAnimationEventTag();
}

