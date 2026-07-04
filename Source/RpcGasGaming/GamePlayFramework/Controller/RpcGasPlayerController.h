// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "RpcGasPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class RPCGASGAMING_API ARpcGasPlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	ARpcGasPlayerController();
	//获取鼠标下的检测
	bool HitResultUnderCursor(FHitResult& OutHitResult) const;

};
