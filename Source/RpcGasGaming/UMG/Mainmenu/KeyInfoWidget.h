// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "KeyInfoWidget.generated.h"

class UInputKeySelector;
class UTextBlock;
/**
 * 
 */
UCLASS()
class RPCGASGAMING_API UKeyInfoWidget : public UUserWidget
{
	GENERATED_BODY()
protected:
	virtual void NativeOnInitialized() override;
	UFUNCTION()
	void OnKeySelectorSelected(FInputChord SelectedKey);
public:
	void UpdatePanel(FName InKeyEventName,FText KeyDescribe,FKey Key);
	FName GetKeyEventName()const {return KeyEventName;}
	void ResetDefaultKey(FKey DefaultKey);
protected:
	UPROPERTY(meta=(BindWidget))
	UTextBlock* KeyEventNameTextBlock;
	UPROPERTY(meta=(BindWidget))
	UInputKeySelector* KeySelector;
	FName KeyEventName;
	FKey CurrentKey;
};
