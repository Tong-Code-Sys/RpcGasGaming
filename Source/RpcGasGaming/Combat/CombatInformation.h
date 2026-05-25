#pragma once

#include "CoreMinimal.h"
#include "CombatInformation.generated.h"

class AWeaponBase;

UENUM()
enum class EProjectileTargetType : uint8
{
	None        UMETA(DisplayName = "无目标"),
	Enemy       UMETA(DisplayName = "追踪角色"),
	Location    UMETA(DisplayName = "飞向坐标")
};

UENUM()
enum class ECalculateDirection : uint8
{
	Forward        UMETA(DisplayName = "前"),
	Backward       UMETA(DisplayName = "后"),
	Left           UMETA(DisplayName = "左"),
	Right          UMETA(DisplayName = "右")
};

USTRUCT(BlueprintType)
struct FCreatureDefaultsSettings : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	TSubclassOf<AWeaponBase> Weapon;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	FName WeaponSocketName;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float Health_Max = 100.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float Health_Current = 100.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float Health_Regen = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mana")
	float Mana_Current = 50.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mana")
	float Mana_Max = 50.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mana")
	float Mana_Regen = 0.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fury")
	float Fury_Current = 50.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fury")
	float Fury_Max = 50.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fury")
	float Fury_Decay = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float Stamina_Current = 80.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float Stamina_Max = 80.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float Stamina_Regen = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Primary")
	float Strength = 10.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Primary")
	float Agility = 10.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Primary")
	float Intelligence = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float Armor = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float MagicResist = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Meta")
	float CreatureLevel = 1.0f;
};
