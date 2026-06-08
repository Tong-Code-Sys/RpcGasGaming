// Fill out your copyright notice in the Description page of Project Settings.


#include "ComboAbilityBase.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "RpcGasGaming/GasFramework/AbilitySystemComponent/RpcGasAbilityComponent.h"
#include "RpcGasGaming/GasFramework/GamePlayTags/GasRpcTags.h"


void UComboAbilityBase::ActivateAbilityFlow()
{
	if (!ComboMontage || !PlayMontageAndBind(ComboMontage, NAME_None, 1.f))
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
		return;
	}
	StartAbilityWatchdog(ComboMontage->GetPlayLength() + 0.1f);
}

void UComboAbilityBase::OnMontageCompleted()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UComboAbilityBase::OnMontageCancelled()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UComboAbilityBase::OnMontageInterrupted()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UComboAbilityBase::CleanupAbilityRuntime()
{
	Super::CleanupAbilityRuntime();
}


