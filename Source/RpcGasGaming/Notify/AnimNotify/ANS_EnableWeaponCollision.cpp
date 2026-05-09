// Fill out your copyright notice in the Description page of Project Settings.


#include "ANS_EnableWeaponCollision.h"
#include "Components/CapsuleComponent.h"
#include "RpcGasGaming/Creature/CreatureBase.h"
#include "RpcGasGaming/Item/Weapon/WeaponBase.h"

void UANS_EnableWeaponCollision::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                             float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	// 统一判空，减少重复调用
	ACreatureBase* Creature = Cast<ACreatureBase>(MeshComp->GetOwner());
	if (!Creature) return;
    
	AWeaponBase* Weapon = Creature->GetCreatureWeapon();
	if (!Weapon) return;
    
	// 只在真的有碰撞体时才操作
	if (Weapon->CollisionCapsule)
	{
		Weapon->CollisionCapsule->SetCollisionProfileName(TEXT("WeaponCollision"));
	}
}

void UANS_EnableWeaponCollision::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                           const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
  
	ACreatureBase* Creature = Cast<ACreatureBase>(MeshComp->GetOwner());
	if (!Creature) return;
    
	AWeaponBase* Weapon = Creature->GetCreatureWeapon();
	if (!Weapon) return;
    
	if (Weapon->CollisionCapsule)
	{
		Weapon->CollisionCapsule->SetCollisionProfileName(TEXT("NoCollision"));
	}
}
