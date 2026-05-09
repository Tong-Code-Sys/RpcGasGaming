// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerPC.h"

APlayerPC::APlayerPC()
{
	bShowMouseCursor = true;
	bEnableClickEvents = true;
}

bool APlayerPC::HitResultUnderCursor(FHitResult& OutHitResult) const
{
	OutHitResult=FHitResult();
	GetHitResultUnderCursor(ECC_GameTraceChannel1,false,OutHitResult);
	return OutHitResult.bBlockingHit;
}


