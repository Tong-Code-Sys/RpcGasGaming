// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RpcGasGaming/Combat/CombatInformation.h"
#include "RpcGasGaming/GasSystem/Abilities/AbilityBase.h"
#include "SorceressCommonAttack.generated.h"

enum class EProjectileTargetType : uint8;
class AProjectileBase;
class UAbilityTask_WaitGameplayEvent;
/**
 * 
 */
UCLASS()
class RPCGASGAMING_API USorceressCommonAttack : public UAbilityBase
{
	GENERATED_BODY()
protected:
	
	//* * * * * * * * *//
	//技能基类逻辑
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	//重写GameEvent回调函数
	virtual void OnAnimationEventReceived(FGameplayEventData Payload) override;
	
	//重写技能激活前的预处理
	virtual void OnPreActivate(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	//重写技能监听的GameEventTag
	virtual FGameplayTag GetAnimationEventTag() const override;
	
	//* * * * * * * * *//
	//技能子类逻辑
	//存储敌人
	UPROPERTY()
	FGameplayAbilityTargetDataHandle CachedTargetData;
	//魔法子弹
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<AProjectileBase> ProjectileClass;
	//未命中、其他物体、敌人
	UPROPERTY()
	EProjectileTargetType ProjectileTargetType=EProjectileTargetType::None;
	//未命中敌人的坐标
	UPROPERTY()
	FVector TargetHitLocation;
};
