// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_FindPatrolLocation.h"

#include "AIController.h"
#include "NavigationSystem.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "RpcGasGaming/Creature/AICharacter/AICharacterBase.h"
#include "RpcGasGaming/ProjectCore/Data/EnemyAIConfig.h"

UBTTask_FindPatrolLocation::UBTTask_FindPatrolLocation()
{
	NodeName = TEXT("Find Patrol Location");
}

EBTNodeResult::Type UBTTask_FindPatrolLocation::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController) return EBTNodeResult::Failed;
	
	APawn* AIPawn = AIController->GetPawn();
	if (!AIPawn) return EBTNodeResult::Failed;
	
	// 联网游戏：AI 行为只在服务器执行
	if (!AIPawn->HasAuthority()) return EBTNodeResult::Failed;
	
	UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	if (!BlackboardComp) return EBTNodeResult::Failed;
	
	UWorld* World = AIPawn->GetWorld();
	if (!World) return EBTNodeResult::Failed;
	
	//巡逻范围
	float PatrolRadius = DefaultPatrolRadius;

	AAICharacterBase* Creature = Cast<AAICharacterBase>(AIPawn);
	if (Creature && Creature->GetAIConfig())
	{
		const UEnemyAIConfig* AIConfig = Creature->GetAIConfig();
		PatrolRadius = AIConfig->PatrolRadius;
	}

	const FVector PatrolCenterLocation =
		BlackboardComp->GetValueAsVector(ReturnLocationKey);

	UNavigationSystemV1* NavSystem = UNavigationSystemV1::GetCurrent(World);
	if (!NavSystem)
	{
		return EBTNodeResult::Failed;
	}

	FNavLocation RandomPatrolLocation;

	const bool bFound = NavSystem->GetRandomReachablePointInRadius(
		PatrolCenterLocation,
		PatrolRadius,
		RandomPatrolLocation
	);
	
	if (!bFound)
	{
		UE_LOG(LogTemp,Error,TEXT("111"))
		return EBTNodeResult::Failed;
	}
	
	BlackboardComp->SetValueAsVector(
		PatrolLocationKey,
		RandomPatrolLocation.Location
	);

	return EBTNodeResult::Succeeded;
}
