// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "DodgeCostMMC.generated.h"

/**
 * 
 */
UCLASS()
class RPCGASGAMING_API UDodgeCostMMC : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()
protected:
	UDodgeCostMMC();
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
};
