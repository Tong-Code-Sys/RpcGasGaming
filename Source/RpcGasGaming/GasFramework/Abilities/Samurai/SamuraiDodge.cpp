// Fill out your copyright notice in the Description page of Project Settings.


#include "SamuraiDodge.h"
#include "AbilitySystemComponent.h"
#include "Abilities\Tasks\AbilityTask_PlayMontageAndWait.h"

void USamuraiDodge::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                                    const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	PlayMontageAndBind(DodgeMontage,NAME_None,1.f);
}

void USamuraiDodge::PlayMontageAndBind(UAnimMontage* MontageToPlay, FName SectionName, float Rate)
{
	if (MontageToPlay)
	{
		//播放蒙太奇
		UAbilityTask_PlayMontageAndWait* PlayMontage = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, MontageToPlay, Rate, SectionName, true, 1, 0, false);
		//绑定回调函数
		PlayMontage->OnBlendedIn.AddDynamic(this, &ThisClass::OnMontageBlendedIn);
		PlayMontage->OnBlendOut.AddDynamic(this, &ThisClass::OnMontageBlendedOut);
		PlayMontage->OnCompleted.AddDynamic(this, &ThisClass::OnMontageCompleted);
		PlayMontage->OnCancelled.AddDynamic(this, &ThisClass::OnMontageCancelled);
		PlayMontage->OnInterrupted.AddDynamic(this, &ThisClass::OnMontageInterrupted);
		PlayMontage->Activate();
	}
}

void USamuraiDodge::OnMontageCompleted()
{
	
}

void USamuraiDodge::OnMontageCancelled()
{
	
}

void USamuraiDodge::OnMontageBlendedIn()
{
	
}

void USamuraiDodge::OnMontageBlendedOut()
{
	
}

void USamuraiDodge::OnMontageInterrupted()
{
	
}

