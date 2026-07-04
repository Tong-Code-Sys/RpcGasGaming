// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "RpcGasGaming/Creature/CreatureBase.h"
#include "RpcGasGaming/UI/RpcGas_WidgetComponent.h"
#include "AbilityBase.generated.h"

/**
 * 
 */

class AAICharacterBase;
class UAbilityTask_PlayMontageAndWait;
class URpcGasAbilityComponent;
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
	
	virtual void OnAbilityStarted();
	
	// ===== Runtime入口 =====
	// Ability Runtime 的实际执行入口。
	// BaseAbility会在ActivateAbility中完成通用Runtime初始化后调用此函数。
	// 子类应在这里实现具体玩法逻辑，而不是直接重写ActivateAbility。
	virtual void ActivateAbilityFlow(){};
	
	virtual void OnAbilityEnded(){};
	
	//清理 Ability Runtime 中所有临时资源,在 EndAbility 或 CancelAbility 时调用，确保：
	//* - 移除 Attribute Delegate
    //* - 清理 Montage Task
    //* - 清除计时器
    //* - 重置 Runtime 状态
    //*- 子类可重写以清理特定 Ability 的额外资源，但必须调用 Super。
	virtual void CleanupAbilityRuntime();
	
	//超时没有结束技能机制，子类决定是否重写
	FTimerHandle AbilityWatchdogTimer;
	void StartAbilityWatchdog(float Duration);
	UFUNCTION()
	virtual void OnAbilityWatchdogTimeout();
	
	// ===== 常用Helper =====
	ACreatureBase* GetCreature() const;
	URpcGasAbilityComponent* GetRpcGasAbilitySystemComponent() const;
	URpcGasAttributeSet* GetRpcGasAttributeSet() const;
	
	// ===== Montage =====
	virtual bool PlayMontageAndBind(UAnimMontage* MontageToPlay,FName SectionName,float Rate);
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

	// ===== Runtime缓存 =====
	TWeakObjectPtr<ACreatureBase> CachedCreature;
	TWeakObjectPtr<URpcGasAbilityComponent> CachedAbilitySystemComponent;
	TWeakObjectPtr<URpcGasAttributeSet> CachedAttributes;
	TArray<FAttributeDelegateBinding> AttributeDelegateHandles;

	// ===== Montage Task =====
	UPROPERTY()
	TObjectPtr<UAbilityTask_PlayMontageAndWait> MontageTask;
	
};
