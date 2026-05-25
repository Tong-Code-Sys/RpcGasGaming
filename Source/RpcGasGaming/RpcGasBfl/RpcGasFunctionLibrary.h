// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "RpcGasFunctionLibrary.generated.h"

class UAbilitySystemComponent;
/**
 * 
 */

UCLASS()
class RPCGASGAMING_API URpcGasFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	// ===== 消耗躲避计算 =====
	UFUNCTION(BlueprintCallable, Category = "Cost")
	static float CalculateDodgeCost(float CreatureLevel, float Agility, float BaseCost);
};
