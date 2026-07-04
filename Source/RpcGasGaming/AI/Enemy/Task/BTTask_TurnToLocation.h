// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "RpcGasGaming/Creature/CreatureBase.h"
#include "BTTask_TurnToLocation.generated.h"

class AAICharacterBase;
/**
 * 
 */
UCLASS()
class RPCGASGAMING_API UBTTask_TurnToLocation : public UBTTaskNode
{
	GENERATED_BODY()
public:

	UBTTask_TurnToLocation();

protected:

	virtual EBTNodeResult::Type ExecuteTask(
		UBehaviorTreeComponent& OwnerComp,
		uint8* NodeMemory
	) override;

	virtual EBTNodeResult::Type AbortTask(
		UBehaviorTreeComponent& OwnerComp,
		uint8* NodeMemory
	) override;

private:

	// CreatureBase 转身完成后会回调这里。
	void HandleTurnToLocationFinished(bool bSucceeded);
	
	/*这个函数只做安全检查和对象获取*/
	bool ResolveTaskContext(
		UBehaviorTreeComponent& OwnerComp,
		AAICharacterBase*& OutCreature,
		UBlackboardComponent*& OutBlackboardComp
	) const;

	// 清理缓存和委托绑定，避免任务结束后还有旧回调。
	void Cleanup();
	
	// 需要转向的目标坐标。
	// 例如巡逻时选择 PatrolLocation，追丢目标时可以选择 LastKnownTargetLocation。
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TargetKey;

	// 当前正在执行这个 Task 的角色。
	// 因为这是 Latent Task，需要缓存起来等待 Ability 完成。
	UPROPERTY()
	TObjectPtr<AAICharacterBase> CachedCreature;

	// 当前行为树组件。
	// Ability 完成后需要用它调用 FinishLatentTask。
	UPROPERTY()
	TObjectPtr<UBehaviorTreeComponent> CachedOwnerComp;
	
	/*从 Blackboard 中解析需要转向的世界坐标。
	 * 支持两种 Key：
	 * 1. Vector Key：直接使用该坐标
	 * 2. Object Key：如果对象是 Actor，则使用 Actor 当前 Location*/
	bool ResolveTurnTargetLocation(
		UBlackboardComponent* BlackboardComp,
		FVector& OutTargetLocation
	) const;
};
