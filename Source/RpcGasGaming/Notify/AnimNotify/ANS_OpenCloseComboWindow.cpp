// Fill out your copyright notice in the Description page of Project Settings.


#include "ANS_OpenCloseComboWindow.h"



#include "RpcGasGaming/Creature/CreatureBase.h"
#include "RpcGasGaming/GasFramework/AbilitySystemComponent/RpcGasAbilityComponent.h"
#include "RpcGasGaming/GasFramework/GamePlayTags/GasRpcTags.h"


void UANS_OpenCloseComboWindow::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                            float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	if (!MeshComp) return;
	CreatureBase = Cast<ACreatureBase>(MeshComp->GetOwner());
	if (!CreatureBase) return;
	URpcGasAbilityComponent* ASC=Cast<URpcGasAbilityComponent>(CreatureBase->GetAbilitySystemComponent());
	if (ASC)
	{
		//ASC->AddLooseGameplayTag(GasRpcTags::GasRpcAbilities::Ability_ComboAttack_ComboWindow);
	}
}

void UANS_OpenCloseComboWindow::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	if (!MeshComp) return;
	CreatureBase = Cast<ACreatureBase>(MeshComp->GetOwner());
	if (!CreatureBase) return;
	URpcGasAbilityComponent* ASC=Cast<URpcGasAbilityComponent>(CreatureBase->GetAbilitySystemComponent());
	if (ASC)
	{
		/*if (ASC->HasMatchingGameplayTag(GasRpcTags::GasRpcAbilities::Ability_ComboAttack_ComboWindow))
		{
			//ASC->RemoveLooseGameplayTag(GasRpcTags::GasRpcAbilities::Ability_ComboAttack_ComboWindow);
		}*/
	}
}
