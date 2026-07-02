// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilityBase.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "RpcGasGaming/GasFramework/AbilitySystemComponent/RpcGasAbilityComponent.h"
#include "RpcGasGaming/GasFramework/AttributeSet/RpcGasAttributeSet.h"
#include "RpcGasGaming/UI/RpcGas_WidgetComponent.h"


void UAbilityBase::PreActivate(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	FOnGameplayAbilityEnded::FDelegate* OnGameplayAbilityEndedDelegate, const FGameplayEventData* TriggerEventData)
{
	Super::PreActivate(Handle, ActorInfo, ActivationInfo, OnGameplayAbilityEndedDelegate, TriggerEventData);
	CachedCreature =
		Cast<ACreatureBase>(ActorInfo->AvatarActor.Get());
	if (CachedCreature.IsValid())
	{
		CachedAbilitySystemComponent =
			Cast<URpcGasAbilityComponent>(
				CachedCreature->GetAbilitySystemComponent()
			);
		CachedAttributes =
			Cast<URpcGasAttributeSet>(
				CachedCreature->GetAttributeSet()
			);
	}
}

void UAbilityBase::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                                   const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	// Runtime安全检查
	if (!CachedCreature.IsValid())
	{
		EndAbility(CurrentSpecHandle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	if (!CachedAbilitySystemComponent.IsValid())
	{
		EndAbility(CurrentSpecHandle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	// 提交Ability（Cost / Cooldown）
	if (!CommitAbility(Handle,ActorInfo,ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	OnAbilityStarted();
	ActivateAbilityFlow();
}

void UAbilityBase::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	OnAbilityEnded();
	CleanupAbilityRuntime();
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UAbilityBase::CancelAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateCancelAbility)
{
	Super::CancelAbility(Handle, ActorInfo, ActivationInfo, bReplicateCancelAbility);
}

void UAbilityBase::OnAbilityStarted()
{
	
}

void UAbilityBase::CleanupAbilityRuntime()
{
	// 1. 清理所有 Attribute Delegate
	for (auto& Binding : AttributeDelegateHandles)
	{
		if (CachedAbilitySystemComponent.IsValid())
		{
			CachedAbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(Binding.Attribute).Remove(Binding.Handle);
		}
	}
	AttributeDelegateHandles.Empty();
	// 2. 清理 MontageTask
	if (MontageTask)
	{
		auto* Task = MontageTask.Get();

		MontageTask = nullptr;

		Task->EndTask();
	}
	// 3. 清理计时器
	if (CachedCreature.IsValid())
	{
		CachedCreature->GetWorldTimerManager().ClearTimer(AbilityWatchdogTimer);
	}
}

void UAbilityBase::StartAbilityWatchdog(float Duration)
{
	if (!CachedCreature.IsValid()) return;
	CachedCreature->GetWorldTimerManager().SetTimer(
		AbilityWatchdogTimer,
		this,
		&ThisClass::OnAbilityWatchdogTimeout,
		Duration,
		false
	);
}

void UAbilityBase::OnAbilityWatchdogTimeout()
{
	if (IsActive())
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
		UE_LOG(LogTemp,Error,TEXT("Ability Watchdog Timeout: %s"),*GetName());
	}
}

ACreatureBase* UAbilityBase::GetCreature() const
{
	return CachedCreature.Get();
}

URpcGasAbilityComponent* UAbilityBase::GetRpcGasAbilitySystemComponent() const
{
	return CachedAbilitySystemComponent.Get();
}

URpcGasAttributeSet* UAbilityBase::GetRpcGasAttributeSet() const
{
	return CachedAttributes.Get();
}

bool UAbilityBase::PlayMontageAndBind(UAnimMontage* MontageToPlay, FName SectionName, float Rate)
{
	if (!MontageToPlay) return false;
	if (MontageTask)
	{
		MontageTask->EndTask();
		MontageTask = nullptr;
	}
	//播放蒙太奇
	MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, MontageToPlay, Rate, SectionName, true, 1, 0, false);
	if (!MontageTask) return false;
	//绑定回调函数
	MontageTask->OnBlendedIn
	      .AddDynamic(this, &ThisClass::OnMontageBlendedIn);
	MontageTask->OnBlendOut
	      .AddDynamic(this, &ThisClass::OnMontageBlendedOut);
	MontageTask->OnCompleted
	      .AddDynamic(this, &ThisClass::OnMontageCompleted);
	MontageTask->OnCancelled
	      .AddDynamic(this, &ThisClass::OnMontageCancelled);
	MontageTask->OnInterrupted
	      .AddDynamic(this, &ThisClass::OnMontageInterrupted);
	MontageTask->Activate();
	
	return true;
}


