// Fill out your copyright notice in the Description page of Project Settings.


#include "SamuraiCommonAttackThree.h"

#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_WaitInputPress.h"
#include "RpcGasGaming/GasSystem/GamePlayTags/GasRpcTags.h"




void USamuraiCommonAttackThree::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                                const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                                const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}

void USamuraiCommonAttackThree::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	GetAbilitySystemComponentFromActorInfo()->RemoveLooseGameplayTag(GasRpcTags::GasRpcAbilities::Ability_ComboAttack_Three);
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void USamuraiCommonAttackThree::OnAnimationEventReceived(FGameplayEventData Payload)
{
	Super::OnAnimationEventReceived(Payload);
}

void USamuraiCommonAttackThree::OnPreActivate(const FGameplayAbilitySpecHandle Handle,
                                         const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                         const FGameplayEventData* TriggerEventData)
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	ASC->AddLooseGameplayTag(GasRpcTags::GasRpcAbilities::Ability_ComboAttack_Three);
}

FGameplayTag USamuraiCommonAttackThree::GetAnimationEventTag() const
{
	return Super::GetAnimationEventTag();
}
