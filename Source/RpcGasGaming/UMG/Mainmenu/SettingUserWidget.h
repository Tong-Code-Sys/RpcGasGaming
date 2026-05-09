// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SettingUserWidget.generated.h"

class UKeySettingWidget;
/**
 * 
 */
UCLASS()
class RPCGASGAMING_API USettingUserWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UKeySettingWidget* GetKeySettingWidget()const{return KeySettingWidget;}
protected:
	UPROPERTY(meta=(BindWidget))
	UKeySettingWidget* KeySettingWidget;
};
