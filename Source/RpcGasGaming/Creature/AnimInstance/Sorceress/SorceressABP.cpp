// Fill out your copyright notice in the Description page of Project Settings.


#include "SorceressABP.h"


#include "GameFramework/CharacterMovementComponent.h"
#include "RpcGasGaming/Creature/CreatureBase.h"

void USorceressABP::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	if (!Creature)
	{
		Creature=Cast<ACreatureBase>(TryGetPawnOwner());
		return;
	}
	SorceressSpeed=Creature->GetVelocity().Length();
	SorceressAcceleration=Creature->GetCharacterMovement()->GetCurrentAcceleration().Length();
	bSorceressIsFalling=Creature->GetCharacterMovement()->IsFalling();
}