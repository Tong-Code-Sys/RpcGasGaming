// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilityBase.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "RpcGasGaming/Combat/CombatInformation.h"

void UAbilityBase::PreActivate(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	FOnGameplayAbilityEnded::FDelegate* OnGameplayAbilityEndedDelegate, const FGameplayEventData* TriggerEventData)
{
	Super::PreActivate(Handle, ActorInfo, ActivationInfo, OnGameplayAbilityEndedDelegate, TriggerEventData);
}

void UAbilityBase::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                                   const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	//1.执行最后的条件检查并扣除相应的资源（如冷却、消耗）
	if (!CommitAbility(Handle,ActorInfo,ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
}

void UAbilityBase::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UAbilityBase::CancelAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateCancelAbility)
{
	Super::CancelAbility(Handle, ActorInfo, ActivationInfo, bReplicateCancelAbility);
}

void UAbilityBase::PlayMontageAndBind(UAnimMontage* MontageToPlay,FName SectionName,float Rate)
{
	if (MontageToPlay)
	{
		//播放蒙太奇
		UAbilityTask_PlayMontageAndWait* PlayMontage = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, MontageToPlay, Rate, SectionName, true, 1, 0, false);
		//绑定回调函数
		PlayMontage->OnBlendedIn.AddDynamic(this, &UAbilityBase::OnMontageBlendedIn);
		PlayMontage->OnBlendOut.AddDynamic(this, &UAbilityBase::OnMontageBlendedOut);
		PlayMontage->OnCompleted.AddDynamic(this, &UAbilityBase::OnMontageCompleted);
		PlayMontage->OnCancelled.AddDynamic(this, &UAbilityBase::OnMontageCancelled);
		PlayMontage->OnInterrupted.AddDynamic(this, &UAbilityBase::OnMontageInterrupted);
		PlayMontage->Activate();
	}
}


ECalculateDirection UAbilityBase::CalculateDirection(const FVector& StartLocation,const FVector& EndLocation,const FRotator& StartRotation)
{
	FVector Direction = (EndLocation - StartLocation).GetSafeNormal();
	if (Direction.IsNearlyZero())return ECalculateDirection::Forward;
	FVector Forward = StartRotation.Vector();
	FVector Right = FRotationMatrix(StartRotation).GetScaledAxis(EAxis::Y);
    
	// 计算相对于前方的角度
	float ForwardDot = FVector::DotProduct(Direction, Forward);
	float RightDot = FVector::DotProduct(Direction, Right);
	float AngleDeg = FMath::RadiansToDegrees(FMath::Atan2(RightDot, ForwardDot));
    
	// 扇形划分（四方向）
	if (AngleDeg >= -45 && AngleDeg <= 45)
		return ECalculateDirection::Forward;
	if (AngleDeg > 45 && AngleDeg < 135)
		return ECalculateDirection::Right;
    if (AngleDeg >= 135 || AngleDeg <= -135)
		return ECalculateDirection::Backward;
	return ECalculateDirection::Left;
}
