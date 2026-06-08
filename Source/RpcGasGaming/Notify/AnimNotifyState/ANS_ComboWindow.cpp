// Fill out your copyright notice in the Description page of Project Settings.


#include "ANS_ComboWindow.h"
#include "RpcGasGaming/Creature/CreatureBase.h"
#include "RpcGasGaming/GasFramework/Components/ComboComponent.h"
#include "RpcGasGaming/GasFramework/GamePlayTags/GasRpcTags.h"


void UANS_ComboWindow::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                            float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	if (!MeshComp) return;
	ACreatureBase* OwnerActor = Cast<ACreatureBase>(MeshComp->GetOwner());
	if (!OwnerActor||!OwnerActor->GetCreatureComboComponent()) return;
	OwnerActor->GetCreatureComboComponent()->NotifyComboWindowBegin();
}

void UANS_ComboWindow::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	if (!MeshComp) return;
	ACreatureBase* OwnerActor = Cast<ACreatureBase>(MeshComp->GetOwner());
	if (!OwnerActor||!OwnerActor->GetCreatureComboComponent()) return;
	OwnerActor->GetCreatureComboComponent()->NotifyComboWindowEnd();
}
