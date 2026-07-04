// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "MotionWarpingComponent.h"
#include "GameFramework/Character.h"
#include "RpcGasGaming/GasFramework/Components/ArmamentComponent.h"
#include "RpcGasGaming/ProjectCore/Information/CombatInformation.h"
#include "CreatureBase.generated.h"

class UEnemyAIConfig;
class UBehaviorTree;
enum class ECalculateDirection : uint8;
class UArmamentComponent;
class UComboComponent;
struct FGameplayEffectSpecHandle;
struct FGameplayTag;
class UAttributeSet;
class UGameplayEffect;
class URpcGasAttributeSet;
class AWeaponBase;
class UGameplayAbility;

//广播ASC和AS已经初始化完毕
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FAscAsInitialize,UAbilitySystemComponent*,ASC,UAttributeSet*,AS);
//广播此单位已经死亡
DECLARE_MULTICAST_DELEGATE(OnCreatureDied);

UCLASS()
class RPCGASGAMING_API ACreatureBase : public ACharacter,public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	
	ACreatureBase();
	//广播ASC和AS已经初始化完毕
	UPROPERTY(BlueprintAssignable, Category = "GAS|Ability&&Attribute")
	FAscAsInitialize OnAscInitialize;
	//广播自己的UI单位死亡
	OnCreatureDied OnDeathForUI;

protected:
	
	virtual void BeginPlay() override;
	virtual void CreatureDodge(){};//闪避

public:
	
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	//*************GAS核心:*************//
	
	UPROPERTY()
	TObjectPtr<URpcGasAttributeSet> AttributeSet = nullptr;
	// 默认拥有的GE，属性的初始化，血量蓝量体力条等恢复
	UPROPERTY(EditDefaultsOnly, Category = "GAS|GameplayEffect")
	TArray<TSubclassOf<UGameplayEffect>> DefaultPassiveEffects;
	// 初始化获取的技能
	UPROPERTY(EditDefaultsOnly, Category = "GAS|GameplayAbility")
	TArray<TSubclassOf<UGameplayAbility>> StartUpCreatureAbilities;
	
	// 赋予初始技能
	virtual void GiveStartUpAbilities();
	// 应用默认被动效果（回血、回体力、回蓝等）
	void ApplyDefaultPassiveEffects();
	// 子类重写，注入差异化初始属性数值
	virtual void ApplyAttributeDefaults(FGameplayEffectSpecHandle& SpecHandle){}
	// 初始化数据表格(根据表格数据初始化属性)
	UPROPERTY(EditAnywhere, Category = "GAS|DataTable")
	UDataTable* CreatureDataTable;
	//单位名称
	UPROPERTY(EditAnywhere, Category = "GAS|CreatureName")
	FName CreatureName;
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	//受击相关
	UPROPERTY(EditAnywhere, Category = "GAS|Death")
	TSubclassOf<UGameplayEffect>DeathStateEffect;
	virtual void HandleDeath(float Damage,ECalculateDirection HitDirection,AActor* InstigatorActor);
	virtual void HandleDamageTaken(float Damage,ECalculateDirection HitDirection,AActor* InstigatorActor);
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_StartDeathRagdoll(FVector_NetQuantizeNormal ImpulseDirection,float ImpulseStrength);
	UPROPERTY()
	ECalculateDirection LastHitDirection = ECalculateDirection::Forward;
	
	//组件相关
	// 动作扭曲组件:
	UPROPERTY(BlueprintReadOnly, Category = "GAS|Component")
	UMotionWarpingComponent* MotionWarpingComponent;
	// 攻击连招组件
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="GAS|Component")
	TObjectPtr<UComboComponent> CreatureComboComponent;
	// 战斗组件
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="GAS|Component")
	TObjectPtr<UArmamentComponent> ArmamentComponent;

public:
	
	FName GetCreatureName() const {return CreatureName;}
	virtual UAttributeSet* GetAttributeSet() const {return nullptr;}
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	AWeaponBase* GetCreatureWeapon() const {return ArmamentComponent->GetEquippedWeapon();}
	UMotionWarpingComponent* GetMotionWarpingComponent() const {return MotionWarpingComponent;}
	UComboComponent* GetCreatureComboComponent() const {return CreatureComboComponent;}
	UArmamentComponent* GetCreatureCombatReactionComponent() const {return ArmamentComponent;}
	ECalculateDirection GetLastHitDirection() const{return LastHitDirection;}
	
protected:
	virtual void OnDeathStarted_Server(){};
};
