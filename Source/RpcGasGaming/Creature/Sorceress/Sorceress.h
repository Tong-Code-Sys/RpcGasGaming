// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RpcGasGaming/Creature/CreatureBase.h"
#include "Sorceress.generated.h"

class APlayerPC;
struct FInputActionValue;
class UCustomKeySaveGame;
class UInputAction;
class UInputMappingContext;
class USpringArmComponent;
class UCameraComponent;

USTRUCT()
struct FUnderCursorHitResult
{
	GENERATED_BODY()
public:
	UPROPERTY()
	bool bHit;
	UPROPERTY()
	FHitResult HitResult;
};

UCLASS()
class RPCGASGAMING_API ASorceress : public ACreatureBase
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ASorceress();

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
	
protected:
	UPROPERTY()
	APlayerPC* PlayerPC;
	UPROPERTY(EditAnywhere)
	UInputMappingContext* IMC_Player;
	UPROPERTY()
	UDataTable* PlayerInputDT;
	UPROPERTY()
	UCustomKeySaveGame* CustomKeySaveGame;
	FKey GetCustomKey(FName KeyEventName);
	UInputAction* GetInputAction(FName KeyEventName);
	void SetUpPlayerInputData(); 
	void RightClick();
	void Move(const FInputActionValue& InputActionValue);
	void AddAxisActionImc(FName KeyEventName,EAxis::Type Axis,bool Negate);
	virtual void LeftClick() override;
	//返回的是鼠标下的HitResult
	FUnderCursorHitResult CachedCursorHit{};
public:
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;
	FUnderCursorHitResult* GetHitResultUnderCursor();
};
