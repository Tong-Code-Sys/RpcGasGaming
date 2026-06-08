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
	//闪避技能蒙太奇
	UPROPERTY(EditAnywhere,category="GAS|Montage")
	TObjectPtr<UAnimMontage> DodgeMontage;
	
	virtual void ActivateAbilityFlow() override;
	
	virtual void CleanupAbilityRuntime() override;
	
	virtual void OnMontageCompleted() override;
	virtual void OnMontageCancelled() override;
	virtual void OnMontageInterrupted() override;
};
