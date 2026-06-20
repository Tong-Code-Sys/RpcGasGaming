// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "ManaRegenMMC.generated.h"

/**
 * 
 */
UCLASS()
class RPCGASGAMING_API UManaRegenMMC : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()
protected:
	UManaRegenMMC();
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
};
