// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "AbilityBase.generated.h"

/**
 * 
 */


enum class ECalculateDirection : uint8;
class UAbilityTask_WaitGameplayEvent;

UCLASS()
class RPCGASGAMING_API UAbilityBase : public UGameplayAbility
{
	GENERATED_BODY()
public:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
protected:
	//技能蒙太奇
	UPROPERTY(EditAnywhere)
	TObjectPtr<UAnimMontage> AbilityMontage;
	//播放蒙太奇函数
	virtual void PlayMontageAndBind(UAnimMontage* MontageToPlay,FName SectionName,float Rate);
	//计时EndAbility保底
	FTimerHandle TimeoutHandle;
	//其他回调EndAbility出问题，靠计时函数EndAbility
	virtual void OnTimeout();
	//回调函数
	UFUNCTION()
	virtual void OnMontageCompleted();
	UFUNCTION()
	virtual void OnMontageCancelled();
	UFUNCTION()
	virtual void OnMontageBlendedIn();
	UFUNCTION()
	virtual void OnMontageBlendedOut();
	UFUNCTION()
	virtual void OnMontageInterrupted();
	//GameEvent事件回调函数
	UFUNCTION()
	virtual void OnAnimationEventReceived(FGameplayEventData Payload);
	//监听GameEvent，等待动画通知发送GameEvent
	UPROPERTY()
	UAbilityTask_WaitGameplayEvent* WaitEventTask;
	// 获取动画事件标签，子类必须重写
	virtual FGameplayTag GetAnimationEventTag() const {return FGameplayTag();}
	//技能激活前的预处理，在动画播放和事件监听之前调用。
	//子类重写此函数来执行技能特有的准备工作（如瞄准、转向、缓存目标数据等）。
	//基类为空实现，不需要预处理的技能无需重写。
	virtual void OnPreActivate(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) {}
	//计算方向
	ECalculateDirection CalculateDirection(const FVector& StartLocation,const FVector& EndLocation,const FRotator& StartRotation);
};
