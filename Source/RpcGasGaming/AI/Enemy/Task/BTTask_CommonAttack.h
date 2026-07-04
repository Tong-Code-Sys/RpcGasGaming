// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_CommonAttack.generated.h"

class AAICharacterBase;
class ACreatureBase;
/**
 * 
 */
UCLASS()
class RPCGASGAMING_API UBTTask_CommonAttack : public UBTTaskNode
{
	GENERATED_BODY()
public:
	UBTTask_CommonAttack();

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
	void HandleAIAttackFinished(bool bSucceeded);
	
	/*这个函数只做安全检查和对象获取*/
	bool ResolveTaskContext(
		UBehaviorTreeComponent& OwnerComp,
		AAICharacterBase*& OutCreature,
		UBlackboardComponent*& OutBlackboardComp
	) const;
	
	// 清理缓存和委托绑定，避免任务结束后还有旧回调。
	void Cleanup();
	

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FName TargetActorKey = TEXT("TargetActor");

	// 当前正在执行这个 Task 的角色。
	// 因为这是 Latent Task，需要缓存起来等待 Ability 完成。
	UPROPERTY()
	TObjectPtr<AAICharacterBase> CachedCreature;

	// 当前行为树组件。
	// Ability 完成后需要用它调用 FinishLatentTask。
	UPROPERTY()
	TObjectPtr<UBehaviorTreeComponent> CachedOwnerComp;
};
