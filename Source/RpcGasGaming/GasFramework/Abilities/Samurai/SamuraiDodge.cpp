// Fill out your copyright notice in the Description page of Project Settings.


#include "SamuraiDodge.h"

#include "RpcGasGaming/GasFramework/AbilitySystemComponent/RpcGasAbilityComponent.h"
#include "RpcGasGaming/GasFramework/GamePlayTags/GasRpcTags.h"

void USamuraiDodge::ActivateAbilityFlow()
{	
	if (!CachedAbilitySystemComponent.Get()) return;
	//播放同时绑定蒙太奇
	if (!PlayMontageAndBind(DodgeMontage,NAME_None,1.0f))
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
		return;
	}
	//给单位添加闪避标签
	CachedAbilitySystemComponent->AddLooseGameplayTag(GasRpcTags::GasRpcStateTags::State_Movement_Dodge);
	//帮绑定超时处理
	StartAbilityWatchdog(DodgeMontage->GetPlayLength()+0.1f);
}

void USamuraiDodge::CleanupAbilityRuntime()
{
	Super::CleanupAbilityRuntime();
	if (CachedAbilitySystemComponent.IsValid())
	{
		CachedAbilitySystemComponent
			->RemoveLooseGameplayTag(
				GasRpcTags::GasRpcStateTags::State_Movement_Dodge
			);
	}
}

void USamuraiDodge::OnMontageCompleted()
{
	UE_LOG(LogTemp,Error,TEXT("MontageCompleted"))
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void USamuraiDodge::OnMontageCancelled()
{
	UE_LOG(LogTemp,Error,TEXT("MontageCancelled"))
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}

void USamuraiDodge::OnMontageInterrupted()
{
	UE_LOG(LogTemp,Error,TEXT("MontageInterrupted"))
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}


