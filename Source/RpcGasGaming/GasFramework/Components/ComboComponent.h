// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ComboComponent.generated.h"


struct FGameplayTag;
class UGameplayAbility;
class UAttributeSet;
class UAbilitySystemComponent;
class URpcGasAbilityComponent;
class ACreatureBase;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RPCGASGAMING_API UComboComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UComboComponent();
	void NotifyComboWindowBegin();
	void NotifyComboWindowEnd();
	void InputComboAttack();
	

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	void HandleAscInitialize();
	UPROPERTY()
	ACreatureBase* CreatureOwner;
	UPROPERTY()
	URpcGasAbilityComponent* OwnerAbilitySystemComponent;
	UFUNCTION()
	void OnOwnerAscInitialize(UAbilitySystemComponent* ASC,UAttributeSet* AS);
	UPROPERTY(EditDefaultsOnly,Category="GAS|ComboAbilities")
	TArray<TSubclassOf<UGameplayAbility>>ComboAbilities;
	UPROPERTY()
	int CurrentComboIndex=0;
	void ResetCombo();
	void GiveComboAbilities();
	UPROPERTY()
	bool bIsCombo=false;
};
