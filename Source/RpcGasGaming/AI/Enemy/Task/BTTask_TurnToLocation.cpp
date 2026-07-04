// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_TurnToLocation.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"
#include "RpcGasGaming/Creature/AICharacter/AICharacterBase.h"

UBTTask_TurnToLocation::UBTTask_TurnToLocation()
{
	NodeName = TEXT("Turn To Location");

	// 这个 Task 会缓存 CachedCreature / CachedOwnerComp。
	// 如果不设置 bCreateNodeInstance，多个 AI 可能共用同一个节点实例，导致状态串掉。
	bCreateNodeInstance = true;

	// 限制 TargetLocationKey 只能选择 Blackboard 里的 Vector 类型 Key。
	TargetKey.AddVectorFilter(
		this,
		GET_MEMBER_NAME_CHECKED(UBTTask_TurnToLocation, TargetKey)
	);
	// 限制 TargetLocationKey 只能选择 Blackboard 里的 Vector 类型 Key。
	TargetKey.AddObjectFilter(
		this,
		GET_MEMBER_NAME_CHECKED(UBTTask_TurnToLocation, TargetKey),
		AActor::StaticClass()
	);
}

EBTNodeResult::Type UBTTask_TurnToLocation::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Cleanup();
	AAICharacterBase* Creature = nullptr;
	UBlackboardComponent* BlackboardComp = nullptr;

	//获取单位和黑板
	if (!ResolveTaskContext(OwnerComp, Creature, BlackboardComp))
	{
		UE_LOG(LogTemp, Warning, TEXT("TurnToLocation Failed: ResolveTaskContext failed"));
		return EBTNodeResult::Failed;
	}

	if (TargetKey.SelectedKeyName.IsNone())
	{
		UE_LOG(LogTemp, Warning, TEXT("TurnToLocation Failed: TargetKey is None"));
		return EBTNodeResult::Failed;
	}

	FVector TargetLocation = FVector::ZeroVector;

	//获取需要转向的坐标
	if (!ResolveTurnTargetLocation(BlackboardComp, TargetLocation))
	{
		UE_LOG(LogTemp, Warning, TEXT("TurnToLocation Failed: ResolveTurnTargetLocation failed. Key = %s"),
			*TargetKey.SelectedKeyName.ToString());

		return EBTNodeResult::Failed;
	}
	

	CachedCreature = Creature;
	CachedOwnerComp = &OwnerComp;

	//结束任务
	Creature->OnTurnToLocationFinished.AddUObject(
		this,
		&UBTTask_TurnToLocation::HandleTurnToLocationFinished
	);

	const bool bStarted = Creature->RequestTurnToLocation(TargetLocation);

	if (!bStarted)
	{
		UE_LOG(LogTemp, Warning, TEXT("TurnToLocation Failed: RequestTurnToLocation returned false"));

		Cleanup();
		return EBTNodeResult::Failed;
	}

	return EBTNodeResult::InProgress;
}

EBTNodeResult::Type UBTTask_TurnToLocation::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	// 行为树分支被打断时会进入这里。
	// 比如巡逻转身过程中发现玩家，非战斗分支被 Abort。
	AAICharacterBase* CreatureToCancel = CachedCreature.Get();

	// 先清理委托，避免 Cancel Ability 时立刻触发回调，
	// 导致已经 Abort 的 Task 又调用 FinishLatentTask。
	Cleanup();

	if (CreatureToCancel)
	{
		CreatureToCancel->CancelTurnToLocation();
	}

	return EBTNodeResult::Aborted;
}

void UBTTask_TurnToLocation::HandleTurnToLocationFinished(bool bSucceeded)
{
	UE_LOG(LogTemp,Error,TEXT("HandleTurnToLocationFinished: bSucceeded = %s"), bSucceeded ? TEXT("true") : TEXT("false"));
	UBehaviorTreeComponent* OwnerComp = CachedOwnerComp.Get();
	if (!OwnerComp)
	{
		Cleanup();
		return;
	}

	// 先清理，避免 FinishLatentTask 后节点状态改变时还残留委托。
	Cleanup();

	FinishLatentTask(
		*OwnerComp,
		bSucceeded ? EBTNodeResult::Succeeded : EBTNodeResult::Failed
	);
}

bool UBTTask_TurnToLocation::ResolveTaskContext(UBehaviorTreeComponent& OwnerComp, AAICharacterBase*& OutCreature,
	UBlackboardComponent*& OutBlackboardComp) const
{
	OutCreature = nullptr;
	OutBlackboardComp = nullptr;

	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController)
	{
		return false;
	}

	APawn* AIPawn = AIController->GetPawn();
	if (!AIPawn)
	{
		return false;
	}

	// 联网游戏里，AI 行为树只应该在服务器上执行。
	if (!AIPawn->HasAuthority())
	{
		return false;
	}

	AAICharacterBase* Creature = Cast<AAICharacterBase>(AIPawn);
	if (!Creature)
	{
		return false;
	}

	UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	if (!BlackboardComp)
	{
		return false;
	}

	OutCreature = Creature;
	OutBlackboardComp = BlackboardComp;
	return true;
}

void UBTTask_TurnToLocation::Cleanup()
{
	if (CachedCreature)
	{
		CachedCreature->OnTurnToLocationFinished.RemoveAll(this);
	}
	CachedCreature = nullptr;
	CachedOwnerComp = nullptr;
}

bool UBTTask_TurnToLocation::ResolveTurnTargetLocation(UBlackboardComponent* BlackboardComp,
	FVector& OutTargetLocation) const
{
	if (!BlackboardComp)
	{
		UE_LOG(LogTemp, Warning, TEXT("ResolveTurnTargetLocation Failed: BlackboardComp is null"));
		return false;
	}

	if (TargetKey.SelectedKeyName.IsNone())
	{
		UE_LOG(LogTemp, Warning, TEXT("ResolveTurnTargetLocation Failed: TargetKey is None"));
		return false;
	}

	const UBlackboardData* BlackboardAsset = BlackboardComp->GetBlackboardAsset();
	if (!BlackboardAsset)
	{
		UE_LOG(LogTemp, Warning, TEXT("ResolveTurnTargetLocation Failed: BlackboardAsset is null"));
		return false;
	}

	const FBlackboard::FKey KeyID = BlackboardAsset->GetKeyID(TargetKey.SelectedKeyName);
	if (KeyID == FBlackboard::InvalidKey)
	{
		UE_LOG(LogTemp, Warning, TEXT("ResolveTurnTargetLocation Failed: Invalid KeyID. Key = %s"),
			*TargetKey.SelectedKeyName.ToString());
		return false;
	}

	const TSubclassOf<UBlackboardKeyType> KeyTypeClass =
	BlackboardAsset->GetKeyType(KeyID);

	if (!KeyTypeClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("ResolveTurnTargetLocation Failed: KeyTypeClass is null. Key = %s"),
			*TargetKey.SelectedKeyName.ToString());

		return false;
	}
	

	// Vector Key：例如 PatrolLocation
	if (KeyTypeClass->IsChildOf(UBlackboardKeyType_Vector::StaticClass()))
	{
		OutTargetLocation = BlackboardComp->GetValueAsVector(
			TargetKey.SelectedKeyName
		);
		return true;
	}

	// Object Key：例如 TargetActor
	if (KeyTypeClass->IsChildOf(UBlackboardKeyType_Object::StaticClass()))
	{
		UObject* TargetObject = BlackboardComp->GetValueAsObject(
			TargetKey.SelectedKeyName
		);

		AActor* TargetActor = Cast<AActor>(TargetObject);
		if (!TargetActor)
		{
			return false;
		}

		OutTargetLocation = TargetActor->GetActorLocation();
		
		return true;
	}
	
	return false;
}
