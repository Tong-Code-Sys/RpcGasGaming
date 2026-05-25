// Fill out your copyright notice in the Description page of Project Settings.


#include "RpcGasFunctionLibrary.h"

float URpcGasFunctionLibrary::CalculateDodgeCost(float CreatureLevel, float Agility, float BaseCost)
{
	float Cost = BaseCost - CreatureLevel * 0.5f - Agility * 0.1f;
	return FMath::Max(-Cost, -5.f);
}
