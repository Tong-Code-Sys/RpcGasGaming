// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "CommonAttackDamageMMC.generated.h"

/**
 * 
 */
UCLASS()
class RPCGASGAMING_API UCommonAttackDamageMMC : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()
protected:
	UCommonAttackDamageMMC();
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
};
