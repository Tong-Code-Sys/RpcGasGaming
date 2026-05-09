// Fill out your copyright notice in the Description page of Project Settings.


#include "LogInUserWidget.h"

#include "Components/CheckBox.h"
#include "Components/EditableTextBox.h"
#include "Kismet/GameplayStatics.h"
#include "RpcGasGaming/SaveGame/AccountSaveGame.h"

#define ACCOUNT_SLOT_NAME "Account"

void ULogInUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	if (UGameplayStatics::DoesSaveGameExist(ACCOUNT_SLOT_NAME,0))
	{
		AccountSaveGame=Cast<UAccountSaveGame>(UGameplayStatics::LoadGameFromSlot(ACCOUNT_SLOT_NAME,0));
		AccountTextBox->SetText(FText::FromString(AccountSaveGame->Account));
		PasswordTextBox->SetText(FText::FromString(AccountSaveGame->Password));
		CheckSaveInfo->SetCheckedState(ECheckBoxState::Checked);
	}
	else
	{
		if (AccountSaveGame)
		{
			UGameplayStatics::DeleteGameInSlot(ACCOUNT_SLOT_NAME,0);
			AccountSaveGame=nullptr;
		}
	}
}

void ULogInUserWidget::LogIn()
{
	if (CheckSaveInfo->IsChecked())
	{
		if (!AccountSaveGame)
		{
			AccountSaveGame=Cast<UAccountSaveGame>(UGameplayStatics::CreateSaveGameObject(UAccountSaveGame::StaticClass()));
		}
		AccountSaveGame->Account=AccountTextBox->GetText().ToString();
		AccountSaveGame->Password=PasswordTextBox->GetText().ToString();
		UGameplayStatics::SaveGameToSlot(AccountSaveGame,ACCOUNT_SLOT_NAME,0);
	}
}
#undef ACCOUNT_SLOT_NAME
