// Fill out your copyright notice in the Description page of Project Settings.


#include "ANS_ControlAnimRate.h"

void UANS_ControlAnimRate::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                       float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	if (UAnimInstance* AnimInstance = MeshComp->GetAnimInstance())
	{
		if (UAnimMontage* Montage = Cast<UAnimMontage>(Animation))
		{
			AnimInstance->Montage_SetPlayRate(Montage, RateBegin);
		}
	}
}

void UANS_ControlAnimRate::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                   const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	if (UAnimInstance* AnimInstance = MeshComp->GetAnimInstance())
	{
		if (UAnimMontage* Montage = Cast<UAnimMontage>(Animation))
		{
			AnimInstance->Montage_SetPlayRate(Montage, RateEnd);
		}
	}
}
