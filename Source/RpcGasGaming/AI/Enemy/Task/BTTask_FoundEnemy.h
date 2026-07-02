// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_FoundEnemy.generated.h"

/**
 * 
 */

UCLASS()
class RPCGASGAMING_API UBTTask_FoundEnemy : public UBTTaskNode
{
	GENERATED_BODY()
public:
	UBTTask_FoundEnemy();
protected:
	virtual EBTNodeResult::Type ExecuteTask(
		UBehaviorTreeComponent& OwnerComp,
		uint8* NodeMemory
	) override;
};
