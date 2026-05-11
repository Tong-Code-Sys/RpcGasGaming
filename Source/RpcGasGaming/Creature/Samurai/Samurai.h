// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RpcGasGaming/Creature/CreatureBase.h"
#include "Samurai.generated.h"

class AWeaponBase;
struct FInputActionValue;
class UInputAction;
class UCustomKeySaveGame;
class UInputMappingContext;
class APlayerPC;
class UCameraComponent;
class USpringArmComponent;

UCLASS()
class RPCGASGAMING_API ASamurai : public ACreatureBase
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ASamurai();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite)
	UCameraComponent* CameraComponent;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite)
	USpringArmComponent* SpringArmComponent;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	//AbilitySystemComponent
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UAttributeSet* GetAttributeSet() const override;
protected:
	//PlayerController
	UPROPERTY()
	APlayerPC* PlayerPC;
	UPROPERTY(EditAnywhere)
	//操作映射
	UInputMappingContext* Imc_Player;
	//输入表格
	UPROPERTY()
	UDataTable* PlayerInputDT;
	//界面设置下存储的按键
	UPROPERTY()
	UCustomKeySaveGame* CustomKeySaveGame;
	//获得自定义按键
	FKey GetCustomKey(FName KeyEventName);
	//获得InputAction
	UInputAction* GetInputAction(FName KeyEventName);
	//设置玩家输入映射等数据
	void SetUpPlayerInputData();
	//武器逻辑
	virtual void SpawnWeapon(FName WeaponSocketName) override;
	/*//设置输入轴修改
	void AddAxisActionImc(FName KeyEventName,EAxis::Type Axis,bool Negate);*/
	/*//移动
	void Move(const FInputActionValue& InputActionValue);*/
public:
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;
protected:
	//点击左键函数
	virtual void LeftClick() override;
	//点击右键函数
	virtual void RightClick() override;
};
