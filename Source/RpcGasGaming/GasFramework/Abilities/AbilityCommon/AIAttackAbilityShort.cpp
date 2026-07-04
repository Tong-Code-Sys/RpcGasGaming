// Fill out your copyright notice in the Description page of Project Settings.


#include "AIAttackAbilityShort.h"

#include "RpcGasGaming/Creature/AICharacter/AICharacterBase.h"

void UAIAttackAbilityShort::OnAbilityStarted()
{
	
}

void UAIAttackAbilityShort::OnAbilityEnded()
{
	AAICharacterBase* Creature = Cast<AAICharacterBase>(GetCreature());
	if (Creature && Creature->HasAuthority())
	{
		// 通知正在等待的 BTTask。
		// 用标记防止异常情况下重复通知。
		if (!bHasNotifiedAttackFinished)
		{
			bHasNotifiedAttackFinished = true;
			Creature->NotifyAttackFinished(bAttackSucceed);
		}
	}
}

void UAIAttackAbilityShort::OnMontageCompleted()
{
	FinishAttackAbility(true, false);
}

void UAIAttackAbilityShort::OnMontageCancelled()
{
	FinishAttackAbility(false, true);
}

void UAIAttackAbilityShort::OnMontageInterrupted()
{
	FinishAttackAbility(false, true);
}

void UAIAttackAbilityShort::ActivateAbilityFlow()
{
	AAICharacterBase* Creature = Cast<AAICharacterBase>(GetCreature());
	if (!Creature)
	{
		FinishAttackAbility(false, true);
		return;
	}

	const UEnemyAIConfig* AIConfig = Creature->GetAIConfig();
	if (!AIConfig)
	{
		FinishAttackAbility(false, true);
		return;
	}

	// 选择 Montage
	int Index = FMath::RandRange(0,AttackShortMontages.Num()-1);
	UAnimMontage* SelectedMontage = AttackShortMontages[Index];
	
	if (!SelectedMontage)
	{
		FinishAttackAbility(false, true);
		return;
	}
	

	// 播放选中的转身 Montage。
	if (!PlayMontageAndBind(
		SelectedMontage,
		NAME_None,
		1.f
	))
	{
		FinishAttackAbility(false, true);
		return;
	}

	// 防止 Montage 没有回调导致 Ability 卡死。
	// 多给一点容错时间。
	const float SafePlayRate = FMath::Max(1.f, 0.01f);
	const float WatchdogDuration = SelectedMontage->GetPlayLength() / SafePlayRate + 0.2f;
	StartAbilityWatchdog(WatchdogDuration);
}

void UAIAttackAbilityShort::FinishAttackAbility(bool bSucceeded, bool bWasCancelled)
{
	bAttackSucceed = bSucceeded;

	EndAbility(
		CurrentSpecHandle,
		CurrentActorInfo,
		CurrentActivationInfo,
		true,
		bWasCancelled
	);
}


