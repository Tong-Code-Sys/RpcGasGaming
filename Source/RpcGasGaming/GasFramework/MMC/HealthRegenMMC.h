// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "HealthRegenMMC.generated.h"

/**
 * 
 */
UCLASS()
class RPCGASGAMING_API UHealthRegenMMC : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()
protected:
	UHealthRegenMMC();
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
};
