// Fill out your copyright notice in the Description page of Project Settings.


#include "GasGameMode.h"

#include "RpcGasGaming/Creature/Player/Samurai/Samurai.h"
#include "RpcGasGaming/GamePlayFramework/Controller/RpcGasPlayerController.h"
#include "RpcGasGaming/GamePlayFramework/PlayerState/MainPlayerState.h"

AGasGameMode::AGasGameMode()
{
	ConstructorHelpers::FClassFinder<ASamurai>PlayerClass(TEXT("/Script/Engine.Blueprint'/Game/Blueprints/Player/Samurai.Samurai_C'"));
	DefaultPawnClass=PlayerClass.Class;
	PlayerControllerClass=ARpcGasPlayerController::StaticClass();
	PlayerStateClass=AMainPlayerState::StaticClass();
}
