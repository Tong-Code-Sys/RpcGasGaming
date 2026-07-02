// Fill out your copyright notice in the Description page of Project Settings.


#include "TribesmanABP.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "RpcGasGaming/Creature/CreatureBase.h"

UTribesmanABP::UTribesmanABP()
{
	IdleRandomRate=FMath::RandRange(0.75, 1.25);
}

void UTribesmanABP::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	if (!Creature)
	{
		Creature=Cast<ACreatureBase>(TryGetPawnOwner());
		return;
	}
	TribesmanSpeed=Creature->GetVelocity().Length();
	TribesmanAcceleration=Creature->GetCharacterMovement()->GetCurrentAcceleration().Length();
	bTribesmanIsFalling=Creature->GetCharacterMovement()->IsFalling();
}
