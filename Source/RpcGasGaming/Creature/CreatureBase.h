// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "MotionWarpingComponent.h"
#include "GameFramework/Character.h"
#include "CreatureBase.generated.h"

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
	virtual void LeftClick(){};//左键攻击等拓展功能
	virtual void RightClick(){};//右键移动等拓展功能
	virtual void CreatureDodge(){};//闪避

public:
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
protected:
	//*************GAS 核心:*************//
	// 属性集
	UPROPERTY()
	TObjectPtr<URpcGasAttributeSet> AttributeSet = nullptr;
	// 默认拥有的GE，属性的初始化，血量蓝量体力条等恢复
	UPROPERTY(EditDefaultsOnly, Category = "GAS|Attributes")
	TArray<TSubclassOf<UGameplayEffect>> DefaultPassiveEffects;
	// 初始化获取的技能
	UPROPERTY(EditDefaultsOnly, Category = "GAS|Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartUpCreatureAbilities;
	
	//*************初始化流程：*************//
	// 赋予初始技能
	virtual void GiveStartUpAbilities();
	// 应用默认被动效果（回血、回体力、回蓝等）
	void ApplyDefaultPassiveEffects();
	// 子类重写，注入差异化初始属性数值
	virtual void ApplyAttributeDefaults(FGameplayEffectSpecHandle& SpecHandle) {}
	// 初始化数据表格(根据表格数据初始化属性)
	UPROPERTY(EditAnywhere, Category = "GAS|DataTable")
	UDataTable* CreatureDataTable;
	//单位名称
	UPROPERTY(EditAnywhere, Category = "GAS|CreatureName")
	FName CreatureName;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GAS|Weapon")
	TObjectPtr<AWeaponBase> UsingWeapon;
	virtual void SpawnWeapon();
	
	// 动作扭曲组件:
	UPROPERTY(BlueprintReadOnly, Category = "GAS|MotionWarping")
	UMotionWarpingComponent* MotionWarpingComponent;
	// 攻击连招组件
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="GAS|Component")
	TObjectPtr<UComboComponent> CreatureComboComponent;

public:
	AWeaponBase* GetCreatureWeapon() const {return UsingWeapon;}
	UMotionWarpingComponent* GetMotionWarpingComponent() const {return MotionWarpingComponent;}
	UComboComponent* GetCreatureComboComponent() const {return CreatureComboComponent;}
};
