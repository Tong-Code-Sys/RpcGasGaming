// Fill out your copyright notice in the Description page of Project Settings.


#include "SamuraiCommonAttackFour.h"

#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_WaitInputPress.h"
#include "RpcGasGaming/GasSystem/GamePlayTags/GasRpcTags.h"




void USamuraiCommonAttackFour::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                               const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                               const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

}

void USamuraiCommonAttackFour::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	GetAbilitySystemComponentFromActorInfo()->RemoveLooseGameplayTag(GasRpcTags::GasRpcAbilities::Ability_ComboAttack_Four);
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void USamuraiCommonAttackFour::OnAnimationEventReceived(FGameplayEventData Payload)
{
	Super::OnAnimationEventReceived(Payload);
}

void USamuraiCommonAttackFour::OnPreActivate(const FGameplayAbilitySpecHandle Handle,
                                         const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                         const FGameplayEventData* TriggerEventData)
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	ASC->AddLooseGameplayTag(GasRpcTags::GasRpcAbilities::Ability_ComboAttack_Four);
}

FGameplayTag USamuraiCommonAttackFour::GetAnimationEventTag() const
{
	return Super::GetAnimationEventTag();
}

