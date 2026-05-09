// Fill out your copyright notice in the Description page of Project Settings.


#include "KeySettingWidget.h"

#include "KeyInfoWidget.h"
#include "Components/ScrollBox.h"
#include "Kismet/GameplayStatics.h"
#include "RpcGasGaming/RpcGasGaming.h"
#include "RpcGasGaming/SaveGame/CustomKeySaveGame.h"

void UKeySettingWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	//加载数据表格
	KeyMappingDataTable=LoadObject<UDataTable>(this,TEXT("/Script/Engine.DataTable'/Game/Data/KeyMapping/DT_KeyMapping.DT_KeyMapping'"));
	/*if (KeyMappingDataTable)
	{
		TSubclassOf<UKeyInfoWidget>WidgetClass=LoadClass<UKeyInfoWidget>(nullptr,TEXT("/Script/UMGEditor.WidgetBlueprint'/Game/UMG/Widget/WidgetKeyInfo.WidgetKeyInfo_C'"));
		
		TArray<FKeyInfoHeader*>KeyInfos;
		KeyMappingDataTable->GetAllRows<FKeyInfoHeader>(TEXT("表格读取失败"), KeyInfos);
		for (int i = 0; i < KeyInfos.Num(); ++i)
		{
			FKeyInfoHeader* KeyInfo=KeyInfos[i];
			UKeyInfoWidget* KeyInfoWidget=CreateWidget<UKeyInfoWidget>(GetOwningPlayer(),WidgetClass);
			KeyInfoWidget->UpdatePanel(KeyInfo->KeyEventName,KeyInfo->DefaultKey);
			//面板装填到滚动容器
			KeySettingScrollBox->AddChild(KeyInfoWidget);
		}
	}*/
	TSubclassOf<UKeyInfoWidget>WidgetClass=LoadClass<UKeyInfoWidget>(nullptr,TEXT("/Script/UMGEditor.WidgetBlueprint'/Game/UMG/Widget/WidgetKeyInfo.WidgetKeyInfo_C'"));
	TMap<FName,uint8*>RowMap = KeyMappingDataTable->GetRowMap();
	//uint8*是虚幻引擎中用来存储地址的数据类型,不对地址的解释方式进行任何的描述
	//int* 中的int代表这个地址指向的空间的解释方式
	for (auto KV : RowMap)
	{
		UKeyInfoWidget* KeyInfoWidget=CreateWidget<UKeyInfoWidget>(GetOwningPlayer(),WidgetClass);
		FKeyInfoHeader*KeyInfo=reinterpret_cast<FKeyInfoHeader*>(KV.Value);
		if (KeyInfo->KeyEventName.IsEmpty())
		{
			continue;
		}
		FKey UserKey=GetUserCustomKey(KV.Key);
		if (!UserKey.IsValid())
		{
			UserKey=KeyInfo->DefaultKey;
		}
		KeyInfoWidget->UpdatePanel(KV.Key,KeyInfo->KeyEventName,UserKey);
		KeySettingScrollBox->AddChild(KeyInfoWidget);
	}
}

void UKeySettingWidget::SaveCustomKey(FName KeyEventName, FKey Key)
{
	if (!CustomKeySaveGame)
	{
		CustomKeySaveGame=Cast<UCustomKeySaveGame>(UGameplayStatics::CreateSaveGameObject(UCustomKeySaveGame::StaticClass()));
	}
	if (CustomKeySaveGame->CustomKey.Contains(KeyEventName))
	{
		CustomKeySaveGame->CustomKey[KeyEventName]=Key;
	}
	else
	{
		CustomKeySaveGame->CustomKey.Add(KeyEventName,Key);
	}
	UGameplayStatics::SaveGameToSlot(CustomKeySaveGame,CUSTOM_KEY_SLOT_NAME,0);
}

FKey UKeySettingWidget::GetUserCustomKey(FName KeyEventName)
{
	FKey Key;
	if (UGameplayStatics::DoesSaveGameExist(CUSTOM_KEY_SLOT_NAME,0))
	{
		if (!CustomKeySaveGame)
		{
			CustomKeySaveGame=Cast<UCustomKeySaveGame>(UGameplayStatics::LoadGameFromSlot(CUSTOM_KEY_SLOT_NAME,0));
		}
		if (CustomKeySaveGame->CustomKey.Contains(KeyEventName))
		{
			return CustomKeySaveGame->CustomKey[KeyEventName];
		}
	}
	return Key;
}

void UKeySettingWidget::ResetAllKeys()
{
	if (CustomKeySaveGame)
	{
		UGameplayStatics::DeleteGameInSlot(CUSTOM_KEY_SLOT_NAME,0);
		CustomKeySaveGame=nullptr;
	}
	if (KeyMappingDataTable)
	{
		TMap<FName,uint8*>RowMap = KeyMappingDataTable->GetRowMap();
		for (int8 i=0;i<KeySettingScrollBox->GetChildrenCount();i++)
		{
			if (UKeyInfoWidget*KeyInfoWidget=Cast<UKeyInfoWidget>(KeySettingScrollBox->GetChildAt(i)))
			{
				if (RowMap.Contains(KeyInfoWidget->GetKeyEventName()))
				{
					FKeyInfoHeader* KeyInfoHeader=reinterpret_cast<FKeyInfoHeader*>(RowMap[KeyInfoWidget->GetKeyEventName()]);
					KeyInfoWidget->ResetDefaultKey(KeyInfoHeader->DefaultKey);
				}
			}
		}
	}
}
