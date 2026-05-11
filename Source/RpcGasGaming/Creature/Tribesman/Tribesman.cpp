// Fill out your copyright notice in the Description page of Project Settings.


#include "Tribesman.h"

#include "AbilitySystemComponent.h"
#include "RpcGasGaming/Component/RpcGasAbilityComponent.h"
#include "RpcGasGaming/Component/RpcGasAttributeSet.h"


// Sets default values
ATribesman::ATribesman()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	TribesmanAsc=CreateDefaultSubobject<URpcGasAbilityComponent>(TEXT("TribesmanAsc"));
	TribesmanAsc->SetIsReplicated(true);
	TribesmanAsc->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
	AttributeSet=CreateDefaultSubobject<URpcGasAttributeSet>(TEXT("RpcGasAttributeSet"));
}

// Called when the game starts or when spawned
void ATribesman::BeginPlay()
{
	Super::BeginPlay();
	if (!IsValid(GetAbilitySystemComponent()))return;
	GetAbilitySystemComponent()->InitAbilityActorInfo(this,this);
	//广播ASC已经初始化完成
	OnAscInitialize.Broadcast(GetAbilitySystemComponent(),GetAttributeSet());
	if (!HasAuthority())return;
	GiveStartUpAbilities();
	InitializeAttribute();
}

UAbilitySystemComponent* ATribesman::GetAbilitySystemComponent() const
{
	return TribesmanAsc;
}

UAttributeSet* ATribesman::GetAttributeSet() const
{
	return AttributeSet;
}

// Called every frame
void ATribesman::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void ATribesman::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

