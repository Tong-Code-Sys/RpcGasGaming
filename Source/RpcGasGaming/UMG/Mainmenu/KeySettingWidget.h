// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "KeySettingWidget.generated.h"

class UCustomKeySaveGame;
class UScrollBox;
class UInputAction;

USTRUCT()
struct FKeyInfoHeader : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere)
	FText KeyEventName;
	UPROPERTY(EditAnywhere)
	FKey DefaultKey;
	UPROPERTY(EditAnywhere)
	UInputAction* InputAction;
};
/**
 * 
 */
UCLASS()
class RPCGASGAMING_API UKeySettingWidget : public UUserWidget
{
	GENERATED_BODY()
protected:
	virtual void NativeOnInitialized() override;
public:
	void SaveCustomKey(FName KeyEventName,FKey Key);
protected:
	UPROPERTY(meta=(BindWidget))
	UScrollBox* KeySettingScrollBox;
	UPROPERTY()
	UDataTable* KeyMappingDataTable;
	UPROPERTY()
	UCustomKeySaveGame* CustomKeySaveGame;
	FKey GetUserCustomKey(FName KeyEventName);
	UFUNCTION(BlueprintCallable)
	void ResetAllKeys();
};
