// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RpcGasGaming/GasFramework/Abilities/AbilityBase.h"
#include "RpcGasGaming/ProjectCore/Data/EnemyAIConfig.h"
#include "TurnToLocationAbilityBase.generated.h"

/**
 * 
 */
UCLASS()
class RPCGASGAMING_API UTurnToLocationAbilityBase : public UAbilityBase
{
	GENERATED_BODY()
	
protected:
	
	virtual void OnAbilityStarted() override;
	virtual void OnAbilityEnded() override;
	// Montage回调
	virtual void OnMontageCompleted() override;
	virtual void OnMontageCancelled() override;
	virtual void OnMontageInterrupted() override;
	
	virtual void ActivateAbilityFlow() override;
	
private:

	/**
	 * 根据角色当前位置和目标点，构造 MotionWarping 的目标 Transform。
	 *
	 * 注意：
	 * 这里的 Location 使用角色当前位置。
	 * Rotation 使用“面向目标点”的旋转。
	 *
	 * 因为这是原地转身，不是位移到目标点。
	 */
	bool BuildTurnWarpTargetTransform(FTransform& OutWarpTargetTransform, float& OutDeltaYaw) const;

	/**
	 * 正常结束或失败结束。
	 * bSucceeded == true：正常完成
	 * bSucceeded == false：失败 / 取消 / 打断
	 */
	void FinishTurnAbility(bool bSucceeded, bool bWasCancelled);
	
	// RootMotion 转身 Montage。
	// 第一版先用一个 Montage，通过 MotionWarping 修正目标方向。
	UPROPERTY(EditDefaultsOnly, Category = "Movement|Turn")
	TObjectPtr<UAnimMontage> TurnMontage;

	// MotionWarping Notify State 里也必须填同样的名字。
	UPROPERTY(EditDefaultsOnly, Category = "Movement|Turn")
	FName TurnWarpTargetName = TEXT("TurnTarget");

	// 小于这个角度就不播放转身 Montage，直接认为转身成功。
	UPROPERTY(EditDefaultsOnly, Category = "Movement|Turn")
	float MinTurnAngle = 30.f;

	// Montage 播放速率。
	UPROPERTY(EditDefaultsOnly, Category = "Movement|Turn")
	float TurnMontagePlayRate = 1.f;

	// 防止 EndAbility 被多次触发时重复通知 BTTask。
	bool bHasNotifiedTurnFinished = false;

	// 本次 Ability 是否成功完成。
	bool bTurnSucceeded = false;
	
public:
	UAnimMontage* SelectTurnMontage(float DeltaYaw,const FEnemyTurnMontageConfig& TurnConfig) const;
};
