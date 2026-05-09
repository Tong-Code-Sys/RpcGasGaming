// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "CustomKeySaveGame.generated.h"

/**
 * 
 */
UCLASS()
class RPCGASGAMING_API UCustomKeySaveGame : public USaveGame
{
	GENERATED_BODY()
public:
	UPROPERTY()
	TMap<FName,FKey> CustomKey;
};
