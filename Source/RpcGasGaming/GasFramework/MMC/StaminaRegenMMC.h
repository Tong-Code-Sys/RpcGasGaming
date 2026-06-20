// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "StaminaRegenMMC.generated.h"

/**
 * 
 */
UCLASS()
class RPCGASGAMING_API UStaminaRegenMMC : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()
protected:
	UStaminaRegenMMC();
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
};
