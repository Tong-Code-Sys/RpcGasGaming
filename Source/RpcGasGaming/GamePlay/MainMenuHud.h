// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "MainMenuHud.generated.h"

class ULogInUserWidget;
class USettingUserWidget;
/**
 * 
 */
UCLASS()
class RPCGASGAMING_API AMainMenuHud : public AHUD
{
	GENERATED_BODY()
protected:
	virtual void BeginPlay() override;
	UFUNCTION(BlueprintCallable)
	void ShowSettingUI();
	UFUNCTION(BlueprintCallable)
	void ShowLogInUI();
public:
	USettingUserWidget*GetSettingUserWidget()const {return SettingUserWidget;}
	UPROPERTY()
	USettingUserWidget* SettingUserWidget;
	UPROPERTY()
	ULogInUserWidget* LogInUserWidget;
};
