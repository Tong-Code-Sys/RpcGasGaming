// Fill out your copyright notice in the Description page of Project Settings.


#include "RpcGasPlayerController.h"

ARpcGasPlayerController::ARpcGasPlayerController()
{
	bShowMouseCursor = true;
	bEnableClickEvents = true;
}

bool ARpcGasPlayerController::HitResultUnderCursor(FHitResult& OutHitResult) const
{
	OutHitResult=FHitResult();
	GetHitResultUnderCursor(ECC_GameTraceChannel1,false,OutHitResult);
	return OutHitResult.bBlockingHit;
}


