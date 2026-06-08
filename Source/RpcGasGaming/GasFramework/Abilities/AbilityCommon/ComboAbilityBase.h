// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RpcGasGaming/GasFramework/Abilities/AbilityBase.h"
#include "ComboAbilityBase.generated.h"

/**
 * 
 */
UCLASS()
class RPCGASGAMING_API UComboAbilityBase : public UAbilityBase
{
	GENERATED_BODY()
	
protected:
	// 连续攻击的蒙太奇
	UPROPERTY(EditAnywhere, Category="GAS|Montage")
    TObjectPtr<UAnimMontage> ComboMontage;
	
	// Ability实际执行入口
	virtual void ActivateAbilityFlow() override;
	
	// Montage回调
	virtual void OnMontageCompleted() override;
	virtual void OnMontageCancelled() override;
	virtual void OnMontageInterrupted() override;
	
	// Cleanup
	virtual void CleanupAbilityRuntime() override;
};


