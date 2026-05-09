// Fill out your copyright notice in the Description page of Project Settings.


#include "GasGameMode.h"

#include "MainPlayerState.h"
#include "PlayerPC.h"
#include "RpcGasGaming/Creature/Samurai/Samurai.h"

AGasGameMode::AGasGameMode()
{
	ConstructorHelpers::FClassFinder<ASamurai>PlayerClass(TEXT("/Script/Engine.Blueprint'/Game/Blueprints/Player/Samurai.Samurai_C'"));
	DefaultPawnClass=PlayerClass.Class;
	PlayerControllerClass=APlayerPC::StaticClass();
	PlayerStateClass=AMainPlayerState::StaticClass();
}
