// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_FoundEnemy.h"

UBTTask_FoundEnemy::UBTTask_FoundEnemy()
{
	NodeName = TEXT("FoundEnemy");
}

EBTNodeResult::Type UBTTask_FoundEnemy::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	return EBTNodeResult::Succeeded;
}
