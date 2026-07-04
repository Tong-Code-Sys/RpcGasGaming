// Fill out your copyright notice in the Description page of Project Settings.


#include "MainMenuGameMode.h"
#include "RpcGasGaming/GamePlayFramework/HUD/MainMenuHud.h"


AMainMenuGameMode::AMainMenuGameMode()
{
	HUDClass=AMainMenuHud::StaticClass();
}
