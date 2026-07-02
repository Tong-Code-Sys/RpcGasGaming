// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "TribesmanABP.generated.h"

class ACreatureBase;
/**
 * 
 */
UCLASS()
class RPCGASGAMING_API UTribesmanABP : public UAnimInstance
{
	GENERATED_BODY()
public:
	UTribesmanABP();
protected:
	UPROPERTY(BlueprintReadOnly)
	float IdleRandomRate = 0.f;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	UPROPERTY(BlueprintReadOnly)
	bool bTribesmanIsFalling= false;
	UPROPERTY(BlueprintReadOnly)
	float TribesmanSpeed= 0.0f;
	UPROPERTY(BlueprintReadOnly)
	float TribesmanAcceleration= 0.0f;
	UPROPERTY()
	ACreatureBase* Creature;
};
