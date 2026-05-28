// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RpcGasGaming/GasFramework/Abilities/AbilityBase.h"
#include "SamuraiDodge.generated.h"

/**
 * 
 */
 
UCLASS()
class RPCGASGAMING_API USamuraiDodge : public UAbilityBase
{
	GENERATED_BODY()
protected:
	//技能蒙太奇
	UPROPERTY(EditAnywhere,category="GAS|Montage")
	TObjectPtr<UAnimMontage> DodgeMontage;
	//播放蒙太奇函数
	virtual void PlayMontageAndBind(UAnimMontage* MontageToPlay,FName SectionName,float Rate);
	//蒙太奇回调函数
	UFUNCTION()
	virtual void OnMontageCompleted();
	UFUNCTION()
	virtual void OnMontageCancelled();
	UFUNCTION()
	virtual void OnMontageBlendedIn();
	UFUNCTION()
	virtual void OnMontageBlendedOut();
	UFUNCTION()
	virtual void OnMontageInterrupted();
	//*****************************//
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, 
		const FGameplayEventData* TriggerEventData) override;
};
