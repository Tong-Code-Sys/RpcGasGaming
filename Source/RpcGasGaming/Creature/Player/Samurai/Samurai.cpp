// Fill out your copyright notice in the Description page of Project Settings.


#include "Samurai.h"
#include "AbilitySystemComponent.h"
#include "RpcGasGaming/GasFramework/GamePlayTags/GasRpcTags.h"


// Sets default values
ASamurai::ASamurai()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	CreatureName="Samurai";
}

// Called when the game starts or when spawned
void ASamurai::BeginPlay()
{
	Super::BeginPlay();
}
	

// Called every frame
void ASamurai::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void ASamurai::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}


void ASamurai::ApplyAttributeDefaults(FGameplayEffectSpecHandle& SpecHandle)
{
	if (!CreatureDataTable)
	{
		CreatureDataTable=LoadObject<UDataTable>(this,TEXT("/Script/Engine.DataTable'/Game/Data/InitCreatureDefaults/DT_CreatureDefaults.DT_CreatureDefaults'"));
	}
	FCreatureDefaultsSettings* Row = CreatureDataTable->FindRow<FCreatureDefaultsSettings>(CreatureName,TEXT("找不到对应单位"));
	if (!Row) return;
	// 生存
	SpecHandle.Data->SetSetByCallerMagnitude(GasRpcTags::GasRpcSetByCallerTags::SetByCaller_Attribute_Health_Current, Row->Health_Current);
	SpecHandle.Data->SetSetByCallerMagnitude(GasRpcTags::GasRpcSetByCallerTags::SetByCaller_Attribute_Health_Max,Row->Health_Max);
	SpecHandle.Data->SetSetByCallerMagnitude(GasRpcTags::GasRpcSetByCallerTags::SetByCaller_Attribute_Health_Regen, Row->Health_Regen);
	
	//法力值
	SpecHandle.Data->SetSetByCallerMagnitude(GasRpcTags::GasRpcSetByCallerTags::SetByCaller_Attribute_Mana_Current, Row->Mana_Current);
	SpecHandle.Data->SetSetByCallerMagnitude(GasRpcTags::GasRpcSetByCallerTags::SetByCaller_Attribute_Mana_Max, Row->Mana_Max);
	SpecHandle.Data->SetSetByCallerMagnitude(GasRpcTags::GasRpcSetByCallerTags::SetByCaller_Attribute_Mana_Regen, Row->Mana_Regen);
    
	//怒气
	SpecHandle.Data->SetSetByCallerMagnitude(GasRpcTags::GasRpcSetByCallerTags::SetByCaller_Attribute_Fury_Current, Row->Fury_Current);
	SpecHandle.Data->SetSetByCallerMagnitude(GasRpcTags::GasRpcSetByCallerTags::SetByCaller_Attribute_Fury_Max, Row->Fury_Max);
	SpecHandle.Data->SetSetByCallerMagnitude(GasRpcTags::GasRpcSetByCallerTags::SetByCaller_Attribute_Fury_Decay, Row->Fury_Decay);
	
	// 体力
	SpecHandle.Data->SetSetByCallerMagnitude(GasRpcTags::GasRpcSetByCallerTags::SetByCaller_Attribute_Stamina_Current, Row->Stamina_Current);
	SpecHandle.Data->SetSetByCallerMagnitude(GasRpcTags::GasRpcSetByCallerTags::SetByCaller_Attribute_Stamina_Max, Row->Stamina_Max);
	SpecHandle.Data->SetSetByCallerMagnitude(GasRpcTags::GasRpcSetByCallerTags::SetByCaller_Attribute_Stamina_Regen, Row->Stamina_Regen);
    
	// 主属性
	SpecHandle.Data->SetSetByCallerMagnitude(GasRpcTags::GasRpcSetByCallerTags::SetByCaller_Attribute_Strength, Row->Strength);
	SpecHandle.Data->SetSetByCallerMagnitude(GasRpcTags::GasRpcSetByCallerTags::SetByCaller_Attribute_Agility, Row->Agility);
	SpecHandle.Data->SetSetByCallerMagnitude(GasRpcTags::GasRpcSetByCallerTags::SetByCaller_Attribute_Intelligence, Row->Intelligence);
    
	// 战斗属性
	SpecHandle.Data->SetSetByCallerMagnitude(GasRpcTags::GasRpcSetByCallerTags::SetByCaller_Attribute_Armor, Row->Armor);
	SpecHandle.Data->SetSetByCallerMagnitude(GasRpcTags::GasRpcSetByCallerTags::SetByCaller_Attribute_MagicResist, Row->MagicResist);
    
	// 等级
	SpecHandle.Data->SetSetByCallerMagnitude(GasRpcTags::GasRpcSetByCallerTags::SetByCaller_Attribute_CreatureLevel, Row->CreatureLevel);
}








/*void ASamurai::Move(const FInputActionValue& InputActionValue)
{
	FVector2D Value = InputActionValue.Get<FVector2D>();
	// 获取控制器的旋转（这个值由鼠标/右摇杆决定）
	FRotator ControlRotation = GetControlRotation();
	//转换为四元数(因为有方法可以直接获得向前向右向量)
	FQuat Quat=ControlRotation.Quaternion();
   //输入操作
	AddMovementInput(Quat.GetForwardVector(), Value.Y);
	AddMovementInput(Quat.GetRightVector(), Value.X); 
}*/
/*void ASamurai::AddAxisActionImc(FName KeyEventName, EAxis::Type Axis, bool Negate)
{
	if (PlayerInputDT)
	{
		if (PlayerInputDT->GetRowMap().Contains(KeyEventName))
		{
			FKeyInfoHeader*KeyInfoHeader=reinterpret_cast<FKeyInfoHeader*>(PlayerInputDT->GetRowMap()[KeyEventName]);
			FKey Key=GetCustomKey(KeyEventName);
			if (!Key.IsValid())
			{
				Key=KeyInfoHeader->DefaultKey;
			}
			FEnhancedActionKeyMapping& KeyMapping=Imc_Player->MapKey(KeyInfoHeader->InputAction,Key);
			if (Negate)
			{
				KeyMapping.Modifiers.Add(NewObject<UInputModifierNegate>(Imc_Player));
			}
			if (Axis==EAxis::Y)
			{
				KeyMapping.Modifiers.Add(NewObject<UInputModifierSwizzleAxis>(Imc_Player));
			}
		}
	}
}*/


