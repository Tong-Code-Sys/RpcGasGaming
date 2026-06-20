// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RpcGasGaming/GasFramework/Abilities/AbilityBase.h"
#include "GetHitAbilityBase.generated.h"

/**
 * 
 */
UCLASS()
class RPCGASGAMING_API UGetHitAbilityBase : public UAbilityBase
{
	GENERATED_BODY()
protected:
	// 四个方向受击蒙太奇
	UPROPERTY(EditAnywhere, Category="GAS|Montage")
	TObjectPtr<UAnimMontage> GetHitFront;
	UPROPERTY(EditAnywhere, Category="GAS|Montage")
	TObjectPtr<UAnimMontage> GetHitBack;
	UPROPERTY(EditAnywhere, Category="GAS|Montage")
	TObjectPtr<UAnimMontage> GetHitLeft;
	UPROPERTY(EditAnywhere, Category="GAS|Montage")
	TObjectPtr<UAnimMontage> GetHitRight;
	
	// Montage回调
	virtual void OnMontageCompleted() override;
	virtual void OnMontageCancelled() override;
	virtual void OnMontageInterrupted() override;
	
	virtual void ActivateAbilityFlow() override;
};
