// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "ComboAttackCostMMC.generated.h"

/**
 * 
 */
UCLASS()
class RPCGASGAMING_API UComboAttackCostMMC : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()
protected:
	UComboAttackCostMMC();
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
};
