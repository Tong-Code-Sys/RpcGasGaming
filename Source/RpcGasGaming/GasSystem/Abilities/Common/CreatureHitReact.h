// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RpcGasGaming/GasSystem/Abilities/AbilityBase.h"
#include "CreatureHitReact.generated.h"

/**
 * 
 */
UCLASS()
class RPCGASGAMING_API UCreatureHitReact : public UAbilityBase
{
	GENERATED_BODY()
protected:
	virtual FGameplayTag GetAnimationEventTag() const override;
	virtual void OnAnimationEventReceived(FGameplayEventData Payload) override;
	virtual void OnTimeout() override;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UAnimMontage> HitForwardMontage;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UAnimMontage> HitBackMontage;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UAnimMontage> HitRightMontage;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UAnimMontage> HitLeftMontage;
	//回调函数
	virtual void OnMontageCompleted() override;
	virtual void OnMontageCancelled() override;
	virtual void OnMontageBlendedIn() override;
	virtual void OnMontageBlendedOut() override;
	virtual void OnMontageInterrupted() override;
};
