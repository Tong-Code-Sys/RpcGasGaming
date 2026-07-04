// Fill out your copyright notice in the Description page of Project Settings.


#include "TurnToLocationAbilityBase.h"

#include "RpcGasGaming/Creature/AICharacter/AICharacterBase.h"

void UTurnToLocationAbilityBase::OnAbilityStarted()
{
	Super::OnAbilityStarted();
}

void UTurnToLocationAbilityBase::OnAbilityEnded()
{
	AAICharacterBase* Creature = Cast<AAICharacterBase>(GetCreature());
	if (Creature && Creature->HasAuthority())
	{
		// 清理 MotionWarping Target。
		Creature->Multicast_RemoveMotionWarpingTarget(TurnWarpTargetName);

		// 通知正在等待的 BTTask。
		// 用标记防止异常情况下重复通知。
		if (!bHasNotifiedTurnFinished)
		{
			bHasNotifiedTurnFinished = true;
			Creature->NotifyTurnToLocationFinished(bTurnSucceeded);
		}
	}
}

void UTurnToLocationAbilityBase::OnMontageCompleted()
{
	FinishTurnAbility(true, false);
}

void UTurnToLocationAbilityBase::OnMontageCancelled()
{
	FinishTurnAbility(false, true);
}

void UTurnToLocationAbilityBase::OnMontageInterrupted()
{
	FinishTurnAbility(false, true);
}

void UTurnToLocationAbilityBase::ActivateAbilityFlow()
{
	AAICharacterBase* Creature = Cast<AAICharacterBase>(GetCreature());
	if (!Creature)
	{
		FinishTurnAbility(false, true);
		return;
	}

	// 转身目标由 BTTask_TurnToLocation 通过
	// Creature->RequestTurnToLocation(TargetLocation) 提前写入。
	FVector TargetLocation = FVector::ZeroVector;
	if (!Creature->GetPendingTurnTargetLocation(TargetLocation))
	{
		FinishTurnAbility(false, true);
		return;
	}

	const UEnemyAIConfig* AIConfig = Creature->GetAIConfig();
	if (!AIConfig)
	{
		FinishTurnAbility(false, true);
		return;
	}

	const FEnemyTurnMontageConfig& TurnConfig = AIConfig->TurnMontageConfig;

	FTransform WarpTargetTransform;
	float DeltaYaw = 0.f;

	// 计算：
	// 1. MotionWarping 使用的目标 Transform
	// 2. 当前朝向到目标朝向的 DeltaYaw
	if (!BuildTurnWarpTargetTransform(WarpTargetTransform, DeltaYaw))
	{
		FinishTurnAbility(false, true);
		return;
	}

	// 根据 DeltaYaw 选择四个转向 Montage 之一。
	UAnimMontage* SelectedMontage = SelectTurnMontage(
		DeltaYaw,
		TurnConfig
	);
	
	if (!SelectedMontage)
	{
		FinishTurnAbility(true, false);
		return;
	}

	// MotionWarping Target 需要服务器和客户端都设置。
	// Montage 播放交给 GAS 的 PlayMontageAndWait。
	// 不要在 Multicast 里再播放 Montage，否则客户端可能重复播放。
	if (Creature->HasAuthority())
	{
		Creature->Multicast_UpdateMotionWarpingTarget(
			TurnWarpTargetName,
			WarpTargetTransform
		);
	}

	// 播放选中的转身 Montage。
	if (!PlayMontageAndBind(
		SelectedMontage,
		NAME_None,
		TurnConfig.PlayRate
	))
	{
		FinishTurnAbility(false, true);
		return;
	}

	// 防止 Montage 没有回调导致 Ability 卡死。
	// 多给一点容错时间。
	const float SafePlayRate = FMath::Max(TurnConfig.PlayRate, 0.01f);
	const float WatchdogDuration = SelectedMontage->GetPlayLength() / SafePlayRate + 0.2f;

	StartAbilityWatchdog(WatchdogDuration);
}
    
	/* 这个函数只负责计算两件事：
	 * 1. OutDeltaYaw：
	 * 2. OutWarpTargetTransform */
bool UTurnToLocationAbilityBase::BuildTurnWarpTargetTransform(FTransform& OutWarpTargetTransform,
	float& OutDeltaYaw) const
{
	if (!CachedCreature.IsValid())
	{
		return false;
	}
	AAICharacterBase* Creature = Cast<AAICharacterBase>(GetCreature());

	FVector TargetLocation = FVector::ZeroVector;
	if (!Creature->GetPendingTurnTargetLocation(TargetLocation))
	{
		return false;
	}

	// 角色真实世界位置。
	// 注意：不要把这里的 Z 改成 0。
	// 因为 MotionWarping Target 的 Location 应该保留角色真实高度。
	const FVector CurrentLocation = CachedCreature->GetActorLocation();
	TargetLocation.Z = CurrentLocation.Z;

	// 只在计算方向时忽略高度差。
	FVector DirectionToTarget = TargetLocation - CurrentLocation;
	DirectionToTarget.Z = 0.f;

	// 目标点太近时，方向没有意义。
	// 这里不要直接当失败，可以认为“不需要转身”。
	if (DirectionToTarget.IsNearlyZero())
	{
		OutDeltaYaw = 0.f;

		OutWarpTargetTransform = FTransform(
			CachedCreature->GetActorRotation(),
			CurrentLocation
		);

		return true;
	}

	const FRotator CurrentRotation = CachedCreature->GetActorRotation();

	// 因为 DirectionToTarget.Z 已经清零，所以 TargetRotation 基本只会有 Yaw。
	const FRotator TargetRotation = DirectionToTarget.Rotation();

	OutDeltaYaw = FMath::FindDeltaAngleDegrees(
		CurrentRotation.Yaw,
		TargetRotation.Yaw
	);

	// 原地转身：
	// Location = 当前角色位置
	// Rotation = 面向目标点的旋转
	OutWarpTargetTransform = FTransform(
		FRotator(0.f, TargetRotation.Yaw, 0.f),
		CurrentLocation
	);

	return true;
}

void UTurnToLocationAbilityBase::FinishTurnAbility(bool bSucceeded, bool bWasCancelled)
{
	bTurnSucceeded = bSucceeded;

	EndAbility(
		CurrentSpecHandle,
		CurrentActorInfo,
		CurrentActivationInfo,
		true,
		bWasCancelled
	);
}

UAnimMontage* UTurnToLocationAbilityBase::SelectTurnMontage(float DeltaYaw,
	const FEnemyTurnMontageConfig& TurnConfig) const
{
	const float DirectAngle = TurnConfig.MoveDirectlyAngle;
    	const float BackAngle = TurnConfig.BackTurnAngle;
    
    	// -30 ~ 30：角度很小，不需要转身，直接移动
    	if (DeltaYaw >= -DirectAngle && DeltaYaw <= DirectAngle)
    	{
    		return nullptr;
    	}
    
    	// 30 ~ 145：向右转
    	if (DeltaYaw > DirectAngle && DeltaYaw < BackAngle)
    	{
    		return TurnConfig.TurnRightMontage;
    	}
    
    	// -30 ~ -145：向左转
    	if (DeltaYaw < -DirectAngle && DeltaYaw > -BackAngle)
    	{
    		return TurnConfig.TurnLeftMontage;
    	}
    
    	// 145 ~ 180：向右后转
    	if (DeltaYaw >= BackAngle)
    	{
    		return TurnConfig.TurnBackRightMontage;
    	}
    
    	// -145 ~ -180：向左后转
    	if (DeltaYaw <= -BackAngle)
    	{
    		return TurnConfig.TurnBackLeftMontage;
    	}
    
    	return nullptr;
}
