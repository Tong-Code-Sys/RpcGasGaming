// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "MotionWarpingComponent.h"
#include "GameFramework/Character.h"
#include "CreatureBase.generated.h"

struct FGameplayEffectSpecHandle;
struct FGameplayTag;
class UAttributeSet;
class UGameplayEffect;
class URpcGasAttributeSet;
class AWeaponBase;
class UGameplayAbility;
//广播ASC和AS已经初始化完毕
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FAscAsInitialize,UAbilitySystemComponent*,ASC,UAttributeSet*,AS);

UCLASS()
class RPCGASGAMING_API ACreatureBase : public ACharacter,public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ACreatureBase();
	virtual UAttributeSet* GetAttributeSet() const {return nullptr;}
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	//广播ASC和AS已经初始化完毕
	UPROPERTY(BlueprintAssignable)
	FAscAsInitialize OnAscInitialize;

protected:
	virtual void BeginPlay() override;
	//鼠标左右键事件
	virtual void LeftClick(){};
	virtual void RightClick(){};
	//闪避事件
	virtual void CreatureDodge(){};

public:
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
protected:
	// GAS 核心:
	// 属性集
	UPROPERTY()
	TObjectPtr<URpcGasAttributeSet> AttributeSet = nullptr;
	// 初始化属性的 GE（蓝图里配）
	UPROPERTY(EditDefaultsOnly, Category = "GAS|Attributes")
	TArray<TSubclassOf<UGameplayEffect>> DefaultPassiveEffects;
	// 初始化属性值GE（基础回血、回体力、回蓝等GE）
	UPROPERTY(EditDefaultsOnly, Category = "GAS|Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartUpCreatureAbilities;
	
	// 初始化流程：
	// 赋予初始技能
	virtual void GiveStartUpAbilities();
	// 应用默认被动效果（回血、回体力、回蓝等）
	void ApplyDefaultPassiveEffects();
	// 子类重写，注入差异化初始数值
	virtual void ApplyAttributeDefaults(FGameplayEffectSpecHandle& SpecHandle) {}
	// 初始化数据表格
	UPROPERTY(EditAnywhere, Category = "GAS|DataTable")
	UDataTable* CreatureDataTable;
	//单位名称
	UPROPERTY(EditAnywhere, Category = "GAS|CreatureName")
	FName CreatureName;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GAS|Weapon")
	TObjectPtr<AWeaponBase> UsingWeapon;
	virtual void SpawnWeapon();
	
	// 动作扭曲:
	UPROPERTY(BlueprintReadOnly, Category = "GAS|MotionWarping")
	UMotionWarpingComponent* MotionWarpingComponent;
	

public:
	AWeaponBase* GetCreatureWeapon() const {return UsingWeapon;}
	UMotionWarpingComponent* GetMotionWarpingComponent() const {return MotionWarpingComponent;}
};
