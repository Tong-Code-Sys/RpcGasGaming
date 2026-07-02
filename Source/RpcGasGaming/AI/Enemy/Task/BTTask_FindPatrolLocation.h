// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_FindPatrolLocation.generated.h"

/**
 * 
 */
UCLASS()
class RPCGASGAMING_API UBTTask_FindPatrolLocation : public UBTTaskNode
{
	GENERATED_BODY()
public:
	
	UBTTask_FindPatrolLocation();

protected:

	virtual EBTNodeResult::Type ExecuteTask(
		UBehaviorTreeComponent& OwnerComp,
		uint8* NodeMemory
	) override;

private:

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FName ReturnLocationKey = TEXT("ReturnLocation");

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FName PatrolLocationKey = TEXT("PatrolLocation");

	UPROPERTY(EditAnywhere, Category = "AI|Default")
	float DefaultPatrolRadius = 600.f;
};
