// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LogInUserWidget.generated.h"

class UAccountSaveGame;
class USaveGame;
class UCheckBox;
class UEditableTextBox;
/**
 * 
 */
UCLASS()
class RPCGASGAMING_API ULogInUserWidget : public UUserWidget
{
	GENERATED_BODY()
protected:
	virtual void NativeOnInitialized() override;
	UPROPERTY()
	UAccountSaveGame* AccountSaveGame;
	UPROPERTY(meta=(BindWidget))
	UEditableTextBox* AccountTextBox;
	UPROPERTY(meta=(BindWidget))
	UEditableTextBox* PasswordTextBox;
	UPROPERTY(meta=(BindWidget))
	UCheckBox* CheckSaveInfo;
	UFUNCTION(BlueprintCallable)
	void LogIn();
};
