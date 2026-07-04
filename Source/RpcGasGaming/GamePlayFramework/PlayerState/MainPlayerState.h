// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "AbilitySystemInterface.h"
#include "MainPlayerState.generated.h"

class UAttributeSet;
class URpcGasAttributeSet;
class URpcGasAbilityComponent;
/**
 * 
 */
UCLASS()
class RPCGASGAMING_API AMainPlayerState : public APlayerState,public IAbilitySystemInterface
{
	GENERATED_BODY()
public:
	AMainPlayerState();
	//ASC组件
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	//AttributeSet
	URpcGasAttributeSet* GetAttributeSet() const {return RpcGasAttributeSet;}
private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<URpcGasAbilityComponent>AbilitySystemComponent;
	UPROPERTY()
	TObjectPtr<URpcGasAttributeSet>RpcGasAttributeSet;
};
