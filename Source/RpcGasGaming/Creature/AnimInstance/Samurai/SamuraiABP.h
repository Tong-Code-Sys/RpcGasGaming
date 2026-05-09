// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "SamuraiABP.generated.h"

class ACreatureBase;
/**
 * 
 */
UCLASS()
class RPCGASGAMING_API USamuraiABP : public UAnimInstance
{
	GENERATED_BODY()
protected:
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	UPROPERTY(BlueprintReadOnly)
	bool bSamuraiIsFalling= false;
	UPROPERTY(BlueprintReadOnly)
	float SamuraiSpeed= 0.0f;
	UPROPERTY(BlueprintReadOnly)
	float SamuraiAcceleration= 0.0f;
	UPROPERTY()
	ACreatureBase* Creature;
};
