// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "DodgeCooldownMMC.generated.h"

/**
 * 
 */
UCLASS()
class RPCGASGAMING_API UDodgeCooldownMMC : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()
protected:
	UDodgeCooldownMMC();
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
};
