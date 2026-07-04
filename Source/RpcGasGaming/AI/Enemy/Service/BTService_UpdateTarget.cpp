// Fill out your copyright notice in the Description page of Project Settings.


#include "BTService_UpdateTarget.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "RpcGasGaming/Creature/CreatureBase.h"
#include "RpcGasGaming/Creature/AICharacter/AICharacterBase.h"
#include "RpcGasGaming/GasFramework/GamePlayTags/GasRpcTags.h"
#include "RpcGasGaming/ProjectCore/Data/EnemyAIConfig.h"


UBTService_UpdateTarget::UBTService_UpdateTarget()
{
	Interval = 0.2f;
	
	// 加一点随机偏移，避免大量 AI 同一帧检测
	RandomDeviation = 0.05f;

	bNotifyTick = true;
}

void UBTService_UpdateTarget::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
	
	FTargetUpdateContext Context;

	if (!BuildTargetUpdateContext(OwnerComp, Context))
	{
		return;
	}

	UpdateTargetState(Context);
}

bool UBTService_UpdateTarget::BuildTargetUpdateContext(UBehaviorTreeComponent& OwnerComp,
	FTargetUpdateContext& OutContext) const
{
	//************************************************//
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController) return false;
	
	APawn* AIPawn = AIController->GetPawn();
	if (!AIPawn) return false;
	
	// 联网游戏：AI 决策只在服务器做
	if (!AIPawn->HasAuthority()) return false;
	
	UWorld* World = AIPawn->GetWorld();
	if (!World) return false;
	
	UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	if (!BlackboardComp) return false;
	//************************************************//

	OutContext.AIPawn = AIPawn;
	OutContext.World = World;
	OutContext.BlackboardComp = BlackboardComp;

	OutContext.DetectRange = DefaultDetectRange;
	OutContext.AttackRange = DefaultAttackRange;
	OutContext.LoseRange = DefaultLoseRange;

	AAICharacterBase* Creature = Cast<AAICharacterBase>(AIPawn);
	if (Creature && Creature->GetAIConfig())
	{
		const UEnemyAIConfig* AIConfig = Creature->GetAIConfig();
		
		OutContext.DetectRange = AIConfig->DetectRange;
		OutContext.AttackRange = AIConfig->AttackRange;
		OutContext.LoseRange = AIConfig->LoseRange;
		OutContext.TargetSwitchDistanceThreshold = AIConfig->TargetSwitchDistance;
	}
	return true;
}

void UBTService_UpdateTarget::UpdateTargetState(const FTargetUpdateContext& Context) const
{
	AActor* CurrentTarget = Cast<AActor>(
		Context.BlackboardComp->GetValueAsObject(TargetActorKey)
	);

	if (!CurrentTarget)
	{
		HandleNoCurrentTarget(Context);
		return;
	}

	HandleCurrentTarget(Context, CurrentTarget);
}

void UBTService_UpdateTarget::HandleNoCurrentTarget(const FTargetUpdateContext& Context) const
{
	APawn* ClosestPlayerPawn = FindClosestPlayerPawn(
			Context.World,
			Context.AIPawn,
			Context.DetectRange
		);

	if (!ClosestPlayerPawn)
	{
		Context.BlackboardComp->SetValueAsBool(IsInAttackRangeKey, false);
		return;
	}

	SetTarget(Context, ClosestPlayerPawn);
}

void UBTService_UpdateTarget::HandleCurrentTarget(const FTargetUpdateContext& Context, AActor* CurrentTarget) const
{
	
	APawn* CurrentTargetPawn = Cast<APawn>(CurrentTarget);

	if (!IsValidTargetPawn(CurrentTargetPawn))
	{
		ClearTargetAndReturnHome(Context.BlackboardComp);
		return;
	}

	const float CurrentTargetDistance = FVector::Dist(
		Context.AIPawn->GetActorLocation(),
		CurrentTargetPawn->GetActorLocation()
	);
	

	if (CurrentTargetDistance > Context.LoseRange)
	{
		ClearTargetAndReturnHome(Context.BlackboardComp);
		return;
	}

	// 注意：这里现在还是 DetectRange。
	// 我们先打印确认它能不能找到另一个玩家。
	APawn* ClosestPlayerPawn = FindClosestPlayerPawn(
		Context.World,
		Context.AIPawn,
		Context.DetectRange
	);

	if (ClosestPlayerPawn && ClosestPlayerPawn != CurrentTargetPawn)
	{
		const float ClosestPlayerDistance = FVector::Dist(
			Context.AIPawn->GetActorLocation(),
			ClosestPlayerPawn->GetActorLocation()
		);

		const float DistanceAdvantage =
			CurrentTargetDistance - ClosestPlayerDistance;
		

		if (DistanceAdvantage >= Context.TargetSwitchDistanceThreshold)
		{
			
			SetTarget(Context, ClosestPlayerPawn);
			return;
		}
	}
	else
	{
		
	}

	const bool bInAttackRange =
		CurrentTargetDistance <= Context.AttackRange;
	
	Context.BlackboardComp->SetValueAsBool(
		IsInAttackRangeKey,
		bInAttackRange
	);
}

void UBTService_UpdateTarget::ClearTargetAndReturnHome(UBlackboardComponent* BlackboardComp) const
{
	if (!BlackboardComp) return;
	
	BlackboardComp->ClearValue(TargetActorKey);
	BlackboardComp->SetValueAsBool(IsInAttackRangeKey, false);
	BlackboardComp->SetValueAsBool(NeedReturnHomeKey, true);
}

APawn* UBTService_UpdateTarget::FindClosestPlayerPawn(UWorld* World, APawn* AIPawn, float MaxRange) const
{
	if (!World || !AIPawn) return nullptr;
	
	APawn* ClosestPawn = nullptr;
	float ClosestDistanceSq = MaxRange * MaxRange;

	const FVector AILocation = AIPawn->GetActorLocation();

	for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
	{
		APlayerController* PlayerController = It->Get();
		if (!PlayerController)
		{
			continue;
		}
		
		APawn* PlayerPawn = PlayerController->GetPawn();
		if (!IsValidTargetPawn(PlayerPawn))
		{
			continue;
		}
		
		const float DistanceSq = FVector::DistSquared(
			AILocation,
			PlayerPawn->GetActorLocation()
		);

		const float Distance = FMath::Sqrt(DistanceSq);
		
		if (DistanceSq <= ClosestDistanceSq)
		{
			ClosestDistanceSq = DistanceSq;
			ClosestPawn = PlayerPawn;
		}
	}
	return ClosestPawn;
}

bool UBTService_UpdateTarget::IsValidTargetPawn(APawn* Pawn) const
{
	if (!IsValid(Pawn))
	{
		return false;
	}
	
	if (!Pawn->IsPlayerControlled()) return false;

	UAbilitySystemComponent* ASC =
		UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Pawn);

	if (!ASC) return false;
	
	if (ASC->HasMatchingGameplayTag(GasRpcTags::GasRpcStateTags::State_Combat_Death))
	{
		return false;
	}

	return true;
}

void UBTService_UpdateTarget::SetTarget(const FTargetUpdateContext& Context, APawn* NewTarget) const
{
	if (!NewTarget)
	{
		return;
	}

	const float DistanceToTarget = FVector::Dist(
		Context.AIPawn->GetActorLocation(),
		NewTarget->GetActorLocation()
	);

	Context.BlackboardComp->SetValueAsObject(TargetActorKey, NewTarget);
	Context.BlackboardComp->SetValueAsBool(NeedReturnHomeKey, false);
	Context.BlackboardComp->SetValueAsBool(
		IsInAttackRangeKey,
		DistanceToTarget <= Context.AttackRange
	);
}
