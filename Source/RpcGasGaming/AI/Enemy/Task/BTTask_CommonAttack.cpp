// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_CommonAttack.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "RpcGasGaming/Creature/CreatureBase.h"

UBTTask_CommonAttack::UBTTask_CommonAttack()
{
	NodeName = TEXT("普通攻击,分为远近两种");
}

EBTNodeResult::Type UBTTask_CommonAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Cleanup();
	ACreatureBase* Creature = nullptr;
	UBlackboardComponent* BlackboardComp = nullptr;
	
	//获取单位和黑板
	if (!ResolveTaskContext(OwnerComp, Creature, BlackboardComp))
	{
		UE_LOG(LogTemp, Warning, TEXT("TurnToLocation Failed: ResolveTaskContext failed"));
		return EBTNodeResult::Failed;
	}
	
	CachedCreature = Creature;
	CachedOwnerComp = &OwnerComp;

	AActor* TargetActor = Cast<AActor>(
		BlackboardComp->GetValueAsObject(TargetActorKey)
	);

	if (!TargetActor) return EBTNodeResult::Failed;
	
	//结束任务
	CachedCreature->OnAIAttackFinished.AddUObject(
		this,
		&UBTTask_CommonAttack::HandleAIAttackFinished
	);

	return CachedCreature->RequestAIAttack(TargetActor)
		? EBTNodeResult::InProgress
		: EBTNodeResult::Failed;
}

EBTNodeResult::Type UBTTask_CommonAttack::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	// 行为树分支被打断时会进入这里。
	// 比如巡逻转身过程中发现玩家，非战斗分支被 Abort。
	ACreatureBase* CreatureToCancel = CachedCreature.Get();

	// 先清理委托，避免 Cancel Ability 时立刻触发回调，
	// 导致已经 Abort 的 Task 又调用 FinishLatentTask。
	Cleanup();

	return EBTNodeResult::Aborted;
}

void UBTTask_CommonAttack::HandleAIAttackFinished(bool bSucceeded)
{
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

bool UBTTask_CommonAttack::ResolveTaskContext(UBehaviorTreeComponent& OwnerComp, ACreatureBase*& OutCreature,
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

	ACreatureBase* Creature = Cast<ACreatureBase>(AIPawn);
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


void UBTTask_CommonAttack::Cleanup()
{
	if (CachedCreature)
	{
		CachedCreature->OnTurnToLocationFinished.RemoveAll(this);
	}
	CachedCreature = nullptr;
	CachedOwnerComp = nullptr;
}
