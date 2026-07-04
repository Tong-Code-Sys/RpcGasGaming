// Fill out your copyright notice in the Description page of Project Settings.


#include "AIAttackAbilityLong.h"

#include "RpcGasGaming/Creature/AICharacter/AICharacterBase.h"

void UAIAttackAbilityLong::OnAbilityStarted()
{
	
}

void UAIAttackAbilityLong::OnAbilityEnded()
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

void UAIAttackAbilityLong::OnMontageCompleted()
{
	FinishAttackAbility(true, false);
}

void UAIAttackAbilityLong::OnMontageCancelled()
{
	FinishAttackAbility(false, true);
}

void UAIAttackAbilityLong::OnMontageInterrupted()
{
	FinishAttackAbility(false, true);
}

void UAIAttackAbilityLong::ActivateAbilityFlow()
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
	int Index = FMath::RandRange(0,AttackLongMontages.Num()-1);
	UAnimMontage* SelectedMontage = AttackLongMontages[Index];
	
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

void UAIAttackAbilityLong::FinishAttackAbility(bool bSucceeded, bool bWasCancelled)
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
