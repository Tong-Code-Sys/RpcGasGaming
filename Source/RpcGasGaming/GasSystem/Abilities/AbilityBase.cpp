// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilityBase.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "RpcGasGaming/Combat/CombatInformation.h"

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
	//2.技能激活前的预处理
	OnPreActivate(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	//3.蒙太奇相关
	PlayMontageAndBind(AbilityMontage,NAME_None,1);
	//4.监听动画事件（通用，标签由子类通过 GetAnimationEventTag() 提供）
	FGameplayTag EventTag = GetAnimationEventTag();
	if (EventTag.IsValid())
	{
		WaitEventTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, EventTag);
		WaitEventTask->EventReceived.AddDynamic(this, &UAbilityBase::OnAnimationEventReceived);
		WaitEventTask->ReadyForActivation();
	}
	float Timeout = AbilityMontage ? AbilityMontage->GetPlayLength() + 0.5f : 2.0f;
	GetWorld()->GetTimerManager().SetTimer(TimeoutHandle, this, &UAbilityBase::OnTimeout, Timeout, false);
}

void UAbilityBase::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	// 清除定时器
	if (GetWorld())GetWorld()->GetTimerManager().ClearTimer(TimeoutHandle);
	// 清理 WaitEventTask
	if (WaitEventTask && !WaitEventTask->IsFinished())WaitEventTask->EndTask();
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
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

void UAbilityBase::OnTimeout()
{
	// 能走到这里，说明 EndAbility 没被调用过，一定是回调失败
	UE_LOG(LogTemp, Error, TEXT("技能超时，强制终结"));
	if (WaitEventTask && !WaitEventTask->IsFinished())WaitEventTask->EndTask();
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}

void UAbilityBase::OnMontageCompleted()
{
	EndAbility(CurrentSpecHandle,CurrentActorInfo,CurrentActivationInfo,true,false);
}

void UAbilityBase::OnMontageCancelled()
{
	EndAbility(CurrentSpecHandle,CurrentActorInfo,CurrentActivationInfo,true,true);
}

void UAbilityBase::OnMontageBlendedIn()
{
	
}

void UAbilityBase::OnMontageInterrupted()
{
	EndAbility(CurrentSpecHandle,CurrentActorInfo,CurrentActivationInfo,true,true);
}

void UAbilityBase::OnMontageBlendedOut()
{
	EndAbility(CurrentSpecHandle,CurrentActorInfo,CurrentActivationInfo,true,false);
}


void UAbilityBase::OnAnimationEventReceived(FGameplayEventData Payload)
{
	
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
