// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RpcGasGaming/GasFramework/Abilities/AbilityBase.h"
#include "AIAttackAbilityShort.generated.h"

/**
 * 
 */
UCLASS()
class RPCGASGAMING_API UAIAttackAbilityShort : public UAbilityBase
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
	void FinishAttackAbility(bool bSucceeded, bool bWasCancelled);
	
	// RootMotion 转身 Montage。
	// 第一版先用一个 Montage，通过 MotionWarping 修正目标方向。
	UPROPERTY(EditDefaultsOnly, Category = "Movement|Attack")
	TArray<TObjectPtr<UAnimMontage>> AttackShortMontages;
	
	// Montage 播放速率。
	UPROPERTY(EditDefaultsOnly, Category = "Movement|Attack")
	float TurnMontagePlayRate = 1.f;

	// 防止 EndAbility 被多次触发时重复通知 BTTask。
	bool bHasNotifiedAttackFinished = false;

	// 本次 Ability 是否成功完成。
	bool bAttackSucceed = false;
	
};
