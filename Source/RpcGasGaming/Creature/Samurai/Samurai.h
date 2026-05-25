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
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	//AttributeSet
	virtual UAttributeSet* GetAttributeSet() const override;
	//AbilitySystemComponent
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	
protected:
	//*===================*//
	//子类初始化单位属性
	virtual void ApplyAttributeDefaults(FGameplayEffectSpecHandle& SpecHandle) override;
	
	//*===================*//
	//按键映射表格
	UPROPERTY()
	UDataTable* PlayerInputDT;
	//界面设置下存储的按键
	UPROPERTY()
	UCustomKeySaveGame* CustomKeySaveGame;
	//操作映射
	UPROPERTY(EditAnywhere,Category = "GAS|Input")
	UInputMappingContext* Imc_Player;
	//获得自定义按键
	FKey GetCustomKey(FName KeyEventName);
	//获得InputAction
	UInputAction* GetInputAction(FName KeyEventName);
	//设置玩家输入映射等数据
	void SetUpPlayerInputData();
	
	//*===================*//
	//PlayerController
	UPROPERTY()
	APlayerPC* PlayerPC;
	/*//移动
	void Move(const FInputActionValue& InputActionValue);*/
	/*//设置输入轴修改
	void AddAxisActionImc(FName KeyEventName,EAxis::Type Axis,bool Negate);*/
	
	
public:
	//调用时机：当 PlayerState 通过网络从服务器同步到客户端时调用。是客户端收到玩家状态时的通知。
	//作用：这是客户端初始化 GAS 的最佳时机。此时客户端拿到了 PlayerState，可以开始同步 ASC 和属性。
	//如果你的 ASC 放在 PlayerState 上，这个回调就是客户端知道“我能安全拿 ASC 了”的信号。
	virtual void OnRep_PlayerState() override;
	//调用时机：当服务器将一个 Pawn 分配给一个 Controller 时调用。简单说，服务器上，玩家控制这个角色时触发。
	//作用：这是服务端初始化玩家 GAS 的最佳时机。因为此时 PlayerState、Controller 都已就绪，可以用来安全地创建 ASC 和 AttributeSet。
	virtual void PossessedBy(AController* NewController) override;

protected:
	//左键调用事件
	virtual void LeftClick() override;
	//右键调用事件
	virtual void RightClick() override;
	//闪避
	virtual void CreatureDodge() override;
};
