#pragma once

#include "CoreMinimal.h"
#include "CombatInformation.generated.h"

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