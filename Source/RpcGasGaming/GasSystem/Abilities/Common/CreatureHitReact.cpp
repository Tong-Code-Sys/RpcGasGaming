// Fill out your copyright notice in the Description page of Project Settings.


#include "CreatureHitReact.h"

#include "RpcGasGaming/Combat/CombatInformation.h"
#include "RpcGasGaming/GasSystem/GamePlayTags/GasRpcTags.h"

FGameplayTag UCreatureHitReact::GetAnimationEventTag() const
{
	return GasRpcTags::Events::Enemy::Event_Enemy_HitReact;
}

void UCreatureHitReact::OnAnimationEventReceived(FGameplayEventData Payload)
{
	switch (CalculateDirection(GetAvatarActorFromActorInfo()->GetActorLocation(),Payload.Instigator->GetActorLocation(),GetAvatarActorFromActorInfo()->GetActorRotation()))
	{
	case ECalculateDirection::Forward:
		PlayMontageAndBind(HitForwardMontage,NAME_None,1);
		break;
	case ECalculateDirection::Backward:
		PlayMontageAndBind(HitBackMontage,NAME_None,1);
		break;
	case ECalculateDirection::Right:
		PlayMontageAndBind(HitRightMontage,NAME_None,1);
		break;
	case ECalculateDirection::Left:
		PlayMontageAndBind(HitLeftMontage,NAME_None,1);
		break;
	}
}

void UCreatureHitReact::OnTimeout()
{
	
}

void UCreatureHitReact::OnMontageCompleted()
{
	
}

void UCreatureHitReact::OnMontageCancelled()
{
	
}

void UCreatureHitReact::OnMontageBlendedIn()
{
	
}

void UCreatureHitReact::OnMontageBlendedOut()
{
	
}

void UCreatureHitReact::OnMontageInterrupted()
{
	
}


