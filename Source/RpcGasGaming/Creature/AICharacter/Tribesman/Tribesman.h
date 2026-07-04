// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RpcGasGaming/Creature/CreatureBase.h"
#include "RpcGasGaming/Creature/AICharacter/AICharacterBase.h"
#include "Tribesman.generated.h"

class URpcGasAbilityComponent;

UCLASS()
class RPCGASGAMING_API ATribesman : public AAICharacterBase
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ATribesman();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UAttributeSet* GetAttributeSet() const override;
	//*===================*//
	//子类初始化单位属性
	virtual void ApplyAttributeDefaults(FGameplayEffectSpecHandle& SpecHandle) override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<URpcGasAbilityComponent> TribesmanAsc;
};
