// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "SorceressABP.generated.h"

class ACreatureBase;
/**
 * 
 */
UCLASS()
class RPCGASGAMING_API USorceressABP : public UAnimInstance
{
	GENERATED_BODY()
protected:
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	UPROPERTY(BlueprintReadOnly)
	bool bSorceressIsFalling= false;
	UPROPERTY(BlueprintReadOnly)
	float SorceressSpeed= 0.0f;
	UPROPERTY(BlueprintReadOnly)
	float SorceressAcceleration= 0.0f;
	UPROPERTY()
	ACreatureBase* Creature;
};
