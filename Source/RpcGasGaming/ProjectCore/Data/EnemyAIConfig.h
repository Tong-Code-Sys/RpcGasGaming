// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Engine/DataAsset.h"
#include "EnemyAIConfig.generated.h"

/**
 * 
 */

USTRUCT(BlueprintType)
struct FEnemyTurnMontageConfig
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Turn")
	TObjectPtr<UAnimMontage> TurnRightMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Turn")
	TObjectPtr<UAnimMontage> TurnLeftMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Turn")
	TObjectPtr<UAnimMontage> TurnBackRightMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Turn")
	TObjectPtr<UAnimMontage> TurnBackLeftMontage;

	// -30 ~ 30 直接移动，不播放转身
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Turn")
	float MoveDirectlyAngle = 30.f;

	// 大于 145 使用后转
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Turn")
	float BackTurnAngle = 145.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Turn")
	float PlayRate = 1.f;
	
};

UCLASS(BlueprintType, Blueprintable)
class RPCGASGAMING_API UEnemyAIConfig : public UDataAsset
{
	GENERATED_BODY()
	
public:
	// 玩家进入这个范围，怪物发现玩家
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI|Range")
	float DetectRange = 1000.f;

	// 玩家进入这个范围，怪物开始攻击
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI|Range")
	float AttackRange = 180.f;

	// 玩家超过这个范围，怪物放弃追击
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI|Range")
	float LoseRange = 1500.f;

	// 巡逻半径，围绕出生点
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI|Patrol")
	float PatrolRadius = 600.f;

	// 巡逻等待时间
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI|Patrol")
	float PatrolWaitTime = 1.5f;

	// 攻击间隔
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI|Combat")
	float AttackInterval = 1.2f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI|Target")
	float TargetSwitchDistance = 200.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI|Abilities")
	TSubclassOf<UGameplayAbility> TurnToLocationAbilityClass;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI|Abilities")
	TSubclassOf<UGameplayAbility> AICommonAttackShort;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI|Abilities")
	TSubclassOf<UGameplayAbility> AICommonAttackLong;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Turn")
	FEnemyTurnMontageConfig TurnMontageConfig;
	
	UPROPERTY(EditDefaultsOnly, Category="AI|Attack")
	float DashAttackDistance = 230.f;
	
};
