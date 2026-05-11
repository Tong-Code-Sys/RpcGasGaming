// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "MotionWarpingComponent.h"
#include "GameFramework/Character.h"
#include "CreatureBase.generated.h"

class UAttributeSet;
class UGameplayEffect;
class URpcGasAttributeSet;
class AWeaponBase;
struct FGameplayTag;
class UGameplayAbility;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FASCInitialize,UAbilitySystemComponent*,ASC,UAttributeSet*,AS);

UCLASS()
class RPCGASGAMING_API ACreatureBase : public ACharacter,public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ACreatureBase();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UAttributeSet* GetAttributeSet() const {return nullptr;}
	
	UPROPERTY(BlueprintAssignable)
	FASCInitialize OnAscInitialize;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void LeftClick();
	virtual void RightClick();

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
protected:
	//属性集
	UPROPERTY()
	TObjectPtr<URpcGasAttributeSet> AttributeSet = nullptr; 
	//武器
	UPROPERTY(EditAnywhere)
	TSubclassOf<AWeaponBase>WeaponClass;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<AWeaponBase>UsingWeapon;
	//生成武器
	virtual void SpawnWeapon(FName WeaponSocketName);
	//动作扭曲插件
	UPROPERTY(BlueprintReadOnly)
	UMotionWarpingComponent* MotionWarpingComponent;
	//激活技能函数
	void ActiveAbility(const FGameplayTag& AbilityTag) const;
	//开始时给予初始技能
	virtual void GiveStartUpAbilities();
	//初始技能，不需要特殊获得
	UPROPERTY(EditDefaultsOnly,Category="Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartUpCreatureAbilities;
	//开始时给予初始属性
	void InitializeAttribute() const;
	//初始化属性
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UGameplayEffect>InitializeAttributeEffect;
	
	
public:
	UMotionWarpingComponent* GetMotionWarpingComponent() const {return MotionWarpingComponent;}
	//连段逻辑
	virtual void ComboAttack();
	AWeaponBase* GetCreatureWeapon() const {return UsingWeapon;}
};
