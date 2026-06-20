// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectTypes.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "RpcGasGaming/GasCore/Information/CombatInformation.h"
#include "RpcGasFormulaLibrary.generated.h"

USTRUCT()
struct FRpcGasGameplayEffectContext : public FGameplayEffectContext
{
	GENERATED_BODY()

public:

	ECalculateDirection HitDirection = ECalculateDirection::Forward;

	virtual UScriptStruct* GetScriptStruct() const override
	{
		return StaticStruct();
	}

	virtual FRpcGasGameplayEffectContext* Duplicate() const override
	{
		return new FRpcGasGameplayEffectContext(*this);
	}

	virtual bool NetSerialize(FArchive& Ar, class UPackageMap* Map, bool& bOutSuccess) override
	{
		bool bSuccess = true;

		Super::NetSerialize(Ar, Map, bSuccess);

		uint8 Dir = (uint8)HitDirection;
		Ar.SerializeBits(&Dir, 3);

		if (Ar.IsLoading())
		{
			HitDirection = (ECalculateDirection)Dir;
		}

		bOutSuccess = bSuccess;
		return true;
	}
};

template<>
struct TStructOpsTypeTraits<FRpcGasGameplayEffectContext>
	: public TStructOpsTypeTraitsBase2<FRpcGasGameplayEffectContext>
{
	enum
	{
		WithNetSerializer = true,
		WithCopy = true
	};
};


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
	// ===== 普通攻击造成伤害公式计算 =====
	static float CalculateComboAttackDamage(float Strength,float Agility);
};
