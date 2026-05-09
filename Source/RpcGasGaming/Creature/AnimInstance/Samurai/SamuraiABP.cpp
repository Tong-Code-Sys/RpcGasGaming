// Fill out your copyright notice in the Description page of Project Settings.


#include "SamuraiABP.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "RpcGasGaming/Creature/CreatureBase.h"

void USamuraiABP::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	if (!Creature)
	{
		Creature=Cast<ACreatureBase>(TryGetPawnOwner());
		return;
	}
	FVector GroundSpeed=Creature->GetVelocity();
	GroundSpeed.Z=0;
	SamuraiSpeed=GroundSpeed.Length();
	SamuraiAcceleration=Creature->GetCharacterMovement()->GetCurrentAcceleration().Length();
	bSamuraiIsFalling=Creature->GetCharacterMovement()->IsFalling();
}
