// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PlayerPC.generated.h"

/**
 * 
 */
UCLASS()
class RPCGASGAMING_API APlayerPC : public APlayerController
{
	GENERATED_BODY()
public:
	APlayerPC();
	//获取鼠标下的检测
	bool HitResultUnderCursor(FHitResult& OutHitResult) const;

};
