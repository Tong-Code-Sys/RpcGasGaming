// Fill out your copyright notice in the Description page of Project Settings.


#include "RpcGasAIController.h"

#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "RpcGasGaming/Creature/CreatureBase.h"
#include "RpcGasGaming/Creature/AICharacter/AICharacterBase.h"


// Sets default values
ARpcGasAIController::ARpcGasAIController()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ARpcGasAIController::BeginPlay()
{
	Super::BeginPlay();
	
}

void ARpcGasAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	
	AAICharacterBase* Creature = Cast<AAICharacterBase>(InPawn);
	BehaviorTreeAsset=Creature->GetBehaviorTree();
	
	if (!InPawn || !BehaviorTreeAsset) return;
	
	UBlackboardComponent* BlackboardComp = nullptr;

	if (!UseBlackboard(BehaviorTreeAsset->BlackboardAsset, BlackboardComp)) return;
	
	InitBlackboardValues(InPawn, BlackboardComp);

	RunBehaviorTree(BehaviorTreeAsset);
}

// Called every frame
void ARpcGasAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ARpcGasAIController::InitBlackboardValues(APawn* InPawn, UBlackboardComponent* BlackboardComp)
{
	if (!InPawn || !BlackboardComp) return;
	
	AAICharacterBase* Creature = Cast<AAICharacterBase>(InPawn);

	if (Creature)
	{
		BlackboardComp->SetValueAsObject(
			TEXT("HomeActor"),
			Creature->GetHomeActor()
		);

		BlackboardComp->SetValueAsVector(
			TEXT("ReturnLocation"),
			Creature->GetReturnLocation()
		);

		BlackboardComp->SetValueAsRotator(
			TEXT("ReturnRotation"),
			Creature->GetReturnRotation()
		);

		BlackboardComp->SetValueAsVector(
			TEXT("PatrolCenterLocation"),
			Creature->GetPatrolCenterLocation()
		);
	}
	else
	{
		BlackboardComp->SetValueAsVector(
			TEXT("ReturnLocation"),
			InPawn->GetActorLocation()
		);

		BlackboardComp->SetValueAsRotator(
			TEXT("ReturnRotation"),
			InPawn->GetActorRotation()
		);

		BlackboardComp->SetValueAsVector(
			TEXT("PatrolCenterLocation"),
			InPawn->GetActorLocation()
		);
	}

	BlackboardComp->SetValueAsBool(TEXT("NeedReturnHome"), false);
	BlackboardComp->ClearValue(TEXT("TargetActor"));
	BlackboardComp->SetValueAsBool(TEXT("IsInAttackRange"), false);
}



