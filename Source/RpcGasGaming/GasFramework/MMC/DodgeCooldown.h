// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "DodgeCooldown.generated.h"

/**
 * 
 */
UCLASS()
class RPCGASGAMING_API UDodgeCooldown : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()
protected:
	UDodgeCooldown();
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
};
