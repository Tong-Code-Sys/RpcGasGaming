// Fill out your copyright notice in the Description page of Project Settings.


#include "KeyInfoWidget.h"

#include "KeySettingWidget.h"
#include "SettingUserWidget.h"
#include "Components/InputKeySelector.h"
#include "Components/PanelWidget.h"
#include "Components/TextBlock.h"
#include "RpcGasGaming/GamePlayFramework/HUD/MainMenuHud.h"

void UKeyInfoWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	//绑定回调函数
	KeySelector->OnKeySelected.AddDynamic(this,&UKeyInfoWidget::OnKeySelectorSelected);
}

void UKeyInfoWidget::OnKeySelectorSelected(FInputChord SelectedKey)
{
	if (CurrentKey==SelectedKey.Key)
	{
		return;
	}
	for (int8 i=0;i<GetParent()->GetChildrenCount();i++)
	{
		if (UKeyInfoWidget* KeyInfoWidget=Cast<UKeyInfoWidget>(GetParent()->GetChildAt(i)))
		{
			if (KeyInfoWidget->CurrentKey==SelectedKey.Key)
			{
				KeySelector->SetSelectedKey(CurrentKey);
				return;
			}
		}
	}
	//存档
	if (AMainMenuHud* MainMenuHud=Cast<AMainMenuHud>(GetOwningPlayer()->GetHUD()))
	{
		MainMenuHud->GetSettingUserWidget()->GetKeySettingWidget()->SaveCustomKey(KeyEventName,SelectedKey.Key);
	}
	CurrentKey=SelectedKey.Key;
}

void UKeyInfoWidget::UpdatePanel(FName InKeyEventName,FText KeyDescribe,FKey Key)
{
	KeyEventNameTextBlock->SetText(KeyDescribe);
	KeySelector->SetSelectedKey(Key);
	KeyEventName=InKeyEventName;
	CurrentKey=Key;
}

void UKeyInfoWidget::ResetDefaultKey(FKey DefaultKey)
{
	if (CurrentKey==DefaultKey)
	{
		return;
	}
	CurrentKey=DefaultKey;
	KeySelector->SetSelectedKey(DefaultKey);
}
