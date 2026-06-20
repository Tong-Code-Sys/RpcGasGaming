// Fill out your copyright notice in the Description page of Project Settings.


#include "ANS_WeaponHitDetection.h"
#include "RpcGasGaming/GasFramework/Components/ArmamentComponent.h"


void UANS_WeaponHitDetection::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                          float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	// 统一判空，减少重复调用
	if (!MeshComp) return;
	AActor* OwnerActor = MeshComp->GetOwner();
	if (!OwnerActor) return;
	UArmamentComponent* CombatComponent =
		OwnerActor->FindComponentByClass<UArmamentComponent>();
	if (CombatComponent)
		CombatComponent->BeginWeaponHitDetection();
}

void UANS_WeaponHitDetection::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                           const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	if (!MeshComp) return;
	AActor* OwnerActor = MeshComp->GetOwner();
	if (!OwnerActor) return;
	UArmamentComponent* CombatComponent =
		OwnerActor->FindComponentByClass<UArmamentComponent>();
	if (CombatComponent)
		CombatComponent->EndWeaponHitDetection();
}
