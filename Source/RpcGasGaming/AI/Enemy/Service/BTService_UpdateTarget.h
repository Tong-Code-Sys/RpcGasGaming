// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTService_UpdateTarget.generated.h"

/**
 * 
 */

struct FTargetUpdateContext
{
	APawn* AIPawn = nullptr;
	UWorld* World = nullptr;
	UBlackboardComponent* BlackboardComp = nullptr;

	float DetectRange = 1000.f;
	float AttackRange = 180.f;
	float LoseRange = 1500.f;
	// 新目标必须比当前目标近这个距离，才切换目标
	float TargetSwitchDistanceThreshold = 200.f;
};

UCLASS()
class RPCGASGAMING_API UBTService_UpdateTarget : public UBTService
{
	GENERATED_BODY()
	
public:
	UBTService_UpdateTarget();

protected:
	

	virtual void TickNode(
		UBehaviorTreeComponent& OwnerComp,
		uint8* NodeMemory,
		float DeltaSeconds
	) override;

private:
	
	bool BuildTargetUpdateContext(
		UBehaviorTreeComponent& OwnerComp,
		FTargetUpdateContext& OutContext
	) const;

	void UpdateTargetState(const FTargetUpdateContext& Context) const;
	
	void HandleNoCurrentTarget(const FTargetUpdateContext& Context) const;
	
	void HandleCurrentTarget(
	const FTargetUpdateContext& Context,
	AActor* CurrentTarget
    ) const;
	
	void ClearTargetAndReturnHome(UBlackboardComponent* BlackboardComp) const;
	
	APawn* FindClosestPlayerPawn(
		UWorld* World,
		APawn* AIPawn,
		float MaxRange
	) const;

	bool IsValidTargetPawn(APawn* Pawn) const;
	
	void SetTarget(
	    const FTargetUpdateContext& Context,
	    APawn* NewTarget
    ) const;
	
protected:
	
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FName TargetActorKey = TEXT("TargetActor");

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FName IsInAttackRangeKey = TEXT("IsInAttackRange");

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FName NeedReturnHomeKey = TEXT("NeedReturnHome");

	// 防止怪物没有配置数据资产时崩逻辑
	UPROPERTY(EditAnywhere, Category = "AI|Default")
	float DefaultDetectRange = 1000.f;

	UPROPERTY(EditAnywhere, Category = "AI|Default")
	float DefaultAttackRange = 180.f;

	UPROPERTY(EditAnywhere, Category = "AI|Default")
	float DefaultLoseRange = 1500.f;
	
};
