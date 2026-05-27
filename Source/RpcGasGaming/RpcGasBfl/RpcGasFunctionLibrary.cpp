// Fill out your copyright notice in the Description page of Project Settings.


#include "RpcGasFunctionLibrary.h"

float URpcGasFunctionLibrary::CalculateDodgeCost(float CreatureLevel, float Agility)
{
	float Cost = FMath::Max(30.f - CreatureLevel * 0.5f - Agility * 0.1f, 1.0f);
	return Cost;
}

float URpcGasFunctionLibrary::CalculateDodgeCD(float CreatureLevel)
{
	float CD = FMath::Max(10.f - CreatureLevel * 0.5f, 1.0f);
	return CD;
}
