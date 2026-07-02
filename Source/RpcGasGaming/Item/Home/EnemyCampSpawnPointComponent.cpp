// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyCampSpawnPointComponent.h"


// Sets default values for this component's properties
UEnemyCampSpawnPointComponent::UEnemyCampSpawnPointComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

	ArrowSize = 1.5f;
	bHiddenInGame = true;
}


// Called when the game starts
void UEnemyCampSpawnPointComponent::BeginPlay()
{
	Super::BeginPlay();

	
}



