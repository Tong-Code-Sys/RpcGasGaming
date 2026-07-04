// Fill out your copyright notice in the Description page of Project Settings.


#include "MainMenuHud.h"

#include "RpcGasGaming/UMG/Mainmenu/LogInUserWidget.h"
#include "RpcGasGaming/UMG/Mainmenu/MainMenuUserWidget.h"
#include "RpcGasGaming/UMG/Mainmenu/SettingUserWidget.h"

void AMainMenuHud::BeginPlay()
{
	Super::BeginPlay();
	TSubclassOf<UMainMenuUserWidget> WidgetClass = LoadClass<UMainMenuUserWidget>(nullptr,TEXT("/Script/UMGEditor.WidgetBlueprint'/Game/UMG/MainMenu/UMG_MainMenu.UMG_MainMenu_C'"));
	if (WidgetClass)
	{
		UMainMenuUserWidget*MainMenuUserWidget=CreateWidget<UMainMenuUserWidget>(GetOwningPlayerController(),WidgetClass);
		if (MainMenuUserWidget)
		{
			MainMenuUserWidget->AddToViewport();
		}
	}
}

void AMainMenuHud::ShowSettingUI()
{
	if (!SettingUserWidget)
	{
		TSubclassOf<USettingUserWidget>WidgetClass=LoadClass<USettingUserWidget>(nullptr,TEXT("/Script/UMGEditor.WidgetBlueprint'/Game/UMG/MainMenu/UMG_Setting.UMG_Setting_C'"));
		SettingUserWidget=CreateWidget<USettingUserWidget>(GetOwningPlayerController(),WidgetClass);
	}
	if (SettingUserWidget&&!SettingUserWidget->IsInViewport())
	{
		SettingUserWidget->AddToViewport();
	}
}

void AMainMenuHud::ShowLogInUI()
{
	if (!LogInUserWidget)
	{
		TSubclassOf<ULogInUserWidget>WidgetClass=LoadClass<ULogInUserWidget>(nullptr,TEXT("/Script/UMGEditor.WidgetBlueprint'/Game/UMG/MainMenu/LogInUserWidget.LogInUserWidget_C'"));
		LogInUserWidget=CreateWidget<ULogInUserWidget>(GetOwningPlayerController(),WidgetClass);
	}
	if (LogInUserWidget&&!LogInUserWidget->IsInViewport())
	{
		LogInUserWidget->AddToViewport();
	}
}
