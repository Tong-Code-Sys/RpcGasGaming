// Fill out your copyright notice in the Description page of Project Settings.


#include "AN_SendCommonAttackEventToActor.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "RpcGasGaming/GasFramework/GamePlayTags/GasRpcTags.h"

void UAN_SendCommonAttackEventToActor::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                              const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	if (IAbilitySystemInterface* ASCInterface = Cast<IAbilitySystemInterface>(MeshComp->GetOwner()))
	{
		UAbilitySystemComponent*Asc=ASCInterface->GetAbilitySystemComponent();
		if (Asc)
		{
			FGameplayEventData Data;
			Data.Instigator = MeshComp->GetOwner();
			//Asc->HandleGameplayEvent(GasRpcTags::GasRpcAbilities::Event_Attack_CommonAttack,&Data);
		}
	}
}
