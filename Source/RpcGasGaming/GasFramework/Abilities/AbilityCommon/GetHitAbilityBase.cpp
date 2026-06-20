// Fill out your copyright notice in the Description page of Project Settings.


#include "GetHitAbilityBase.h"

void UGetHitAbilityBase::OnMontageCompleted()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UGetHitAbilityBase::OnMontageCancelled()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UGetHitAbilityBase::OnMontageInterrupted()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UGetHitAbilityBase::ActivateAbilityFlow()
{
	ACreatureBase* Creature = CachedCreature.Get();
	if (!Creature)
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
		return;
	}
	UAnimMontage* GetHitMontage = GetHitFront;
	switch (CachedCreature->GetLastHitDirection()) {
		case ECalculateDirection::Forward:
		GetHitMontage = GetHitFront;
			break;
		case ECalculateDirection::Backward:
		GetHitMontage = GetHitBack;
			break;
		case ECalculateDirection::Left:
		GetHitMontage = GetHitLeft;
			break;
		case ECalculateDirection::Right:
		GetHitMontage = GetHitRight;
			break;
	}
	if (!GetHitMontage || !PlayMontageAndBind(GetHitMontage, NAME_None, 1.f))
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
		return;
	}
	StartAbilityWatchdog(GetHitMontage->GetPlayLength() + 0.1f);
}
