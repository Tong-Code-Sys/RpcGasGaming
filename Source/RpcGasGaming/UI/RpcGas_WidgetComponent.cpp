// Fill out your copyright notice in the Description page of Project Settings.


#include "RpcGas_WidgetComponent.h"

#include "RpcGasGaming/Component/RpcGasAbilityComponent.h"
#include "RpcGasGaming/Component/RpcGasAttributeSet.h"
#include "RpcGasGaming/Creature/CreatureBase.h"


// Sets default values for this component's properties
URpcGas_WidgetComponent::URpcGas_WidgetComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void URpcGas_WidgetComponent::BeginPlay()
{
	Super::BeginPlay();
	InitAbilitySystemData();
	if (!IsAscInitialized())
	{
		CreatureBase->OnAscInitialize.AddDynamic(this,&URpcGas_WidgetComponent::OnAscInitialized);
	}
}


// Called every frame
void URpcGas_WidgetComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                             FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void URpcGas_WidgetComponent::InitAbilitySystemData()
{
	CreatureBase = Cast<ACreatureBase>(GetOwner());
	RpcGasAttributeSet = Cast<URpcGasAttributeSet>(CreatureBase->GetAttributeSet());
	RpcGasAbilityComponent=Cast<URpcGasAbilityComponent>(CreatureBase->GetAbilitySystemComponent());
}

bool URpcGas_WidgetComponent::IsAscInitialized() const
{
	return RpcGasAbilityComponent.IsValid()&&RpcGasAttributeSet.IsValid();
}

void URpcGas_WidgetComponent::OnAscInitialized(UAbilitySystemComponent* ASC, UAttributeSet* AS)
{
	RpcGasAttributeSet = Cast<URpcGasAttributeSet>(AS);
	RpcGasAbilityComponent=Cast<URpcGasAbilityComponent>(ASC);
}

