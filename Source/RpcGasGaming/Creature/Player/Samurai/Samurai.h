// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RpcGasGaming/Creature/CreatureBase.h"
#include "RpcGasGaming/Creature/Player/PlayerCharacterBase.h"
#include "Samurai.generated.h"

struct FInputActionValue;
class AWeaponBase;
class UInputAction;
class UCustomKeySaveGame;
class UInputMappingContext;
class ARpcGasPlayerController;
class UCameraComponent;
class USpringArmComponent;

UCLASS()
class RPCGASGAMING_API ASamurai : public APlayerCharacterBase
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ASamurai();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	
protected:
	//子类初始化单位属性
	virtual void ApplyAttributeDefaults(FGameplayEffectSpecHandle& SpecHandle) override;
	
	
	/*//移动
	void Move(const FInputActionValue& InputActionValue);*/
	/*//设置输入轴修改
	void AddAxisActionImc(FName KeyEventName,EAxis::Type Axis,bool Negate);*/

	
};
