// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "RpcGasGaming/GasCore/Information/CombatInformation.h"
#include "RpcGasFormulaLibrary.generated.h"


class UAbilitySystemComponent;


UCLASS()
class RPCGASGAMING_API URpcGasFormulaLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	// ===== 计算方向 =====
	static ECalculateDirection CalculateDirection(const FVector& StartLocation,const FVector& EndLocation,const FRotator& StartRotation);
	// ===== 躲避消耗体力公式计算 =====
	static float CalculateDodgeCost(float CreatureLevel, float Agility);
	// ===== 躲避技能CD公式计算 =====
	static float CalculateDodgeCD(float CreatureLevel);
	// ===== 连段攻击消耗体力公式计算 =====
	static float CalculateComboAttackCost(float Strength);
};
