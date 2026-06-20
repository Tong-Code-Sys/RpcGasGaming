// Fill out your copyright notice in the Description page of Project Settings.


#include "RpcGasFormulaLibrary.h"

ECalculateDirection URpcGasFormulaLibrary::CalculateDirection(const FVector& StartLocation, const FVector& EndLocation,
	const FRotator& StartRotation)
{
	FVector Direction = (EndLocation - StartLocation).GetSafeNormal();
	if (Direction.IsNearlyZero())return ECalculateDirection::Forward;
	FVector Forward = StartRotation.Vector();
	FVector Right = FRotationMatrix(StartRotation).GetScaledAxis(EAxis::Y);
    
	// 计算相对于前方的角度
	float ForwardDot = FVector::DotProduct(Direction, Forward);
	float RightDot = FVector::DotProduct(Direction, Right);
	float AngleDeg = FMath::RadiansToDegrees(FMath::Atan2(RightDot, ForwardDot));
    
	// 扇形划分（四方向）
	if (AngleDeg >= -45 && AngleDeg <= 45)
		return ECalculateDirection::Forward;
	if (AngleDeg > 45 && AngleDeg < 135)
		return ECalculateDirection::Right;
	if (AngleDeg >= 135 || AngleDeg <= -135)
		return ECalculateDirection::Backward;
	return ECalculateDirection::Left;
}

float URpcGasFormulaLibrary::CalculateDodgeCost(float CreatureLevel, float Agility)
{
	float Cost = FMath::Max(30.f - CreatureLevel * 0.5f - Agility * 0.1f, 1.0f);
	return Cost;
}

float URpcGasFormulaLibrary::CalculateDodgeCD(float CreatureLevel)
{
	float CD = FMath::Max(1.f - CreatureLevel * 0.5f, 1.0f);
	return CD;
}

float URpcGasFormulaLibrary::CalculateComboAttackCost(float Strength)
{
	float Cost = FMath::Max(10.f - Strength * 0.1f, 1.0f);
	return Cost;
}

float URpcGasFormulaLibrary::CalculateComboAttackDamage(float Strength, float Agility)
{
	float Damage = 10 + FMath::Max(Strength, Agility);
	return Damage;
}
