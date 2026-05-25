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

//通过 AddLooseGameplayTag 添加的标签“不会被复制”（are not replicated），需要开发者自己确保在服务器和客户端正确添加。

UCLASS()
class RPCGASGAMING_API UAbilityBase : public UGameplayAbility
{
	GENERATED_BODY()
public:
	//在 ActivateAbility 之前调用,是引擎在真正激活技能前给你的一个预处理钩子
	virtual void PreActivate
	(const FGameplayAbilitySpecHandle Handle, 
		const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo,
		FOnGameplayAbilityEnded::FDelegate* OnGameplayAbilityEndedDelegate, 
		const FGameplayEventData* TriggerEventData = nullptr) override;
	//能力的实际入口,要在这个函数里执行逻辑并在合适时调用 CommitAbility（提交资源/冷却）
	virtual void ActivateAbility
	(const FGameplayAbilitySpecHandle Handle, 
		const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;
	//能力结束的清理：移除 tags、移除跟踪的 GameplayCues、通知AbilitySystemComponent、结束/清理任务等
	virtual void EndAbility
	(const FGameplayAbilitySpecHandle Handle, 
		const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, 
		bool bReplicateEndAbility, bool bWasCancelled) override;
	//被外部取消时的处理（会调用 EndAbility），并可能会 replicate 取消到对端。
	virtual void CancelAbility(const FGameplayAbilitySpecHandle Handle, 
		const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, 
		bool bReplicateCancelAbility) override;
protected:
	
	//计算方向
	ECalculateDirection CalculateDirection(const FVector& StartLocation,const FVector& EndLocation,const FRotator& StartRotation);
	
	//*****************************//
	//技能蒙太奇
	UPROPERTY(EditAnywhere)
	TObjectPtr<UAnimMontage> AbilityMontage;
	//播放蒙太奇函数
	virtual void PlayMontageAndBind(UAnimMontage* MontageToPlay,FName SectionName,float Rate);
	//蒙太奇回调函数
	UFUNCTION()
	virtual void OnMontageCompleted(){};
	UFUNCTION()
	virtual void OnMontageCancelled(){};
	UFUNCTION()
	virtual void OnMontageBlendedIn(){};
	UFUNCTION()
	virtual void OnMontageBlendedOut(){};
	UFUNCTION()
	virtual void OnMontageInterrupted(){};
	//*****************************//
};
