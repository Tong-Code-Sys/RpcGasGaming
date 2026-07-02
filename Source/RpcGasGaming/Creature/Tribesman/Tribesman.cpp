// Fill out your copyright notice in the Description page of Project Settings.


#include "Tribesman.h"

#include "AbilitySystemComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "RpcGasGaming/GamePlay/RpcGasAIController.h"
#include "RpcGasGaming/GasCore/Information/CombatInformation.h"
#include "RpcGasGaming/GasFramework/AbilitySystemComponent/RpcGasAbilityComponent.h"
#include "RpcGasGaming/GasFramework/AttributeSet/RpcGasAttributeSet.h"
#include "RpcGasGaming/GasFramework/GamePlayTags/GasRpcTags.h"


// Sets default values
ATribesman::ATribesman()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	TribesmanAsc=CreateDefaultSubobject<URpcGasAbilityComponent>(TEXT("TribesmanAsc"));
	TribesmanAsc->SetIsReplicated(true);
	//Minimal,    // 只同步必要的属性变化到客户端，用于减少带宽。GE 会在客户端生成但只有必要属性同步。
	//Mixed,      // 混合模式，重要属性同步，其他属性客户端可预测。
    //Full        // 全量同步，GE 的所有属性变化都会复制到客户端。带宽消耗最大，但完全保证服务器和客户端一致。
	TribesmanAsc->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	AttributeSet=CreateDefaultSubobject<URpcGasAttributeSet>(TEXT("RpcGasAttributeSet"));
	CreatureName="Tribesman";
	AIControllerClass=ARpcGasAIController::StaticClass();
}

// Called when the game starts or when spawned
void ATribesman::BeginPlay()
{
	Super::BeginPlay();
	if (!IsValid(GetAbilitySystemComponent()))return;
	GetAbilitySystemComponent()->InitAbilityActorInfo(this,this);
	if (HasAuthority())
	{
		GiveStartUpAbilities();
		ApplyDefaultPassiveEffects();
	}
	if (!ArmamentComponent) return;
	ArmamentComponent->SpawnDefaultWeapon();
	//广播ASC已经初始化完成
	OnAscInitialize.Broadcast(GetAbilitySystemComponent(),GetAttributeSet());
}

UAbilitySystemComponent* ATribesman::GetAbilitySystemComponent() const
{
	return TribesmanAsc;
}

UAttributeSet* ATribesman::GetAttributeSet() const
{
	return AttributeSet;
}

void ATribesman::ApplyAttributeDefaults(FGameplayEffectSpecHandle& SpecHandle)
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

// Called every frame
void ATribesman::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void ATribesman::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

