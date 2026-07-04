// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RpcGasGaming/Creature/CreatureBase.h"
#include "AICharacterBase.generated.h"

//敌人出生点 / 脱战返回 / 巡逻中心信息
USTRUCT(BlueprintType)
struct FEnemyHomeInfo
{
	GENERATED_BODY()
	
	UPROPERTY()
	TObjectPtr<AActor> HomeActor = nullptr;
	
	// 敌人脱战后回到的位置和朝向
	UPROPERTY()
	FTransform ReturnTransform = FTransform::Identity;
	
	// 巡逻中心，可以是出生点，也可以是篝火/营地中心
	UPROPERTY()
	FVector PatrolCenterLocation = FVector::ZeroVector;
	
	UPROPERTY()
	bool bHasHomeInfo = false;
};

// 广播完成转身
DECLARE_MULTICAST_DELEGATE_OneParam(FTurnToLocationFinishedSignature, bool bSucceeded);
// AI攻击完成回调。
DECLARE_MULTICAST_DELEGATE_OneParam(FAIAttackFinishedSignature, bool bSucceeded);

UCLASS()
class RPCGASGAMING_API AAICharacterBase : public ACreatureBase
{
	GENERATED_BODY()

public:
	AAICharacterBase();

protected:
	virtual void BeginPlay() override;

public:
	UBehaviorTree* GetBehaviorTree() const {return AIBehaviorTree;}
	UEnemyAIConfig* GetAIConfig() const {return EnemyAIConfig;}
	
protected:
	//AI相关：
	UPROPERTY(EditAnywhere)
	TObjectPtr<UBehaviorTree> AIBehaviorTree;
	// 选择一个派生自 UEnemyAIConfig 的 Blueprint 类
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "AI")
	TObjectPtr<UEnemyAIConfig> EnemyAIConfig;
	//出身点的信息
	UPROPERTY()
	FEnemyHomeInfo HomeInfo;
	
public:
	
	void SetHomeInfo(
		AActor* InHomeActor,
		const FTransform& InReturnTransform,
		const FVector& InPatrolCenterLocation
	);
	//起始点相关
	AActor* GetHomeActor() const;
	FVector GetReturnLocation() const;
	FRotator GetReturnRotation() const;
	FTransform GetReturnTransform() const;
	FVector GetPatrolCenterLocation() const;
	
	// BTTask 会监听这个委托，等待转身 Ability 结束。
	FTurnToLocationFinishedSignature OnTurnToLocationFinished;
	// 行为树请求角色转向某个世界坐标。
	bool RequestTurnToLocation(const FVector& TargetLocation);
	// 行为树被中断时调用，用来取消当前转身Ability。
	void CancelTurnToLocation();
	// 转身 Ability 结束时调用，用来通知正在等待的BTTask。
	void NotifyTurnToLocationFinished(bool bSucceeded);
	/* 转身 Ability 激活后，用这个函数读取行为树传进来的目标点。*/
	bool GetPendingTurnTargetLocation(FVector& OutTargetLocation) const;
	/* 转身完成 / 失败 / 取消后清理目标点。*/
	void ClearPendingTurnTargetLocation();

protected:
	// 行为树传给转身 Ability 的目标点。
	UPROPERTY()
	FVector PendingTurnTargetLocation = FVector::ZeroVector;
	// 不要用 FVector 是否为 Zero 判断目标是否有效。因为世界原点 (0,0,0) 也可能是合法目标点。
	UPROPERTY()
	bool bHasPendingTurnTargetLocation = false;
	
public:
	/* AI攻击目标 */
	bool RequestAIAttack(const AActor* TargetActor) const;
	// 行为树被中断时调用，用来取消当前AI攻击。
	void CancelAIAttack();
	// 攻击 Ability 结束时调用，用来通知正在等待的BTTask。
	void NotifyAttackFinished(bool bSucceeded);
	// BTTask 会监听这个委托，等待攻击 Ability 结束。
	FAIAttackFinishedSignature OnAIAttackFinished;
	
	/*同步 MotionWarping Target。服务器调用，所有端都会设置同一个 WarpTarget。这样 RootMotion Montage 在客户端也能按同样目标做 MotionWarping。*/
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_UpdateMotionWarpingTarget(
		FName WarpTargetName,
		const FTransform& WarpTargetTransform
	);

	/*清理 MotionWarping Target。转身结束、取消、被打断时调用。*/
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_RemoveMotionWarpingTarget(FName WarpTargetName);
	
protected:
	virtual void OnDeathStarted_Server() override;
};
