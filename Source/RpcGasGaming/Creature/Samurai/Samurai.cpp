// Fill out your copyright notice in the Description page of Project Settings.


#include "Samurai.h"
#include "AbilitySystemComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"
#include "RpcGasGaming/RpcGasGaming.h"
#include "RpcGasGaming/GamePlay/MainPlayerState.h"
#include "RpcGasGaming/GamePlay/PlayerPC.h"
#include "RpcGasGaming/GasFramework/Abilities/Samurai/SamuraiAttackCommon.h"
#include "RpcGasGaming/GasFramework/AttributeSet/RpcGasAttributeSet.h"
#include "RpcGasGaming/GasFramework/GamePlayTags/GasRpcTags.h"
#include "RpcGasGaming/SaveGame/CustomKeySaveGame.h"
#include "RpcGasGaming/UMG/Mainmenu/KeySettingWidget.h"

#define ADD_ACTION_IMC(EventName) if (PlayerInputDT->GetRowMap().Contains(TEXT(EventName)))\
			{\
				FKeyInfoHeader* KeyInfoHeader=reinterpret_cast<FKeyInfoHeader*>(PlayerInputDT->GetRowMap()[TEXT(EventName)]);\
				FKey Key = GetCustomKey(TEXT(EventName));\
					{\
					if (!Key.IsValid())\
					{\
						Key=KeyInfoHeader->DefaultKey;\
					}\
					Imc_Player->MapKey(KeyInfoHeader->InputAction,Key);\
					}\
			}

// Sets default values
ASamurai::ASamurai()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	CreatureName="Samurai";
	CameraComponent=CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	SpringArmComponent=CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComponent"));
	SpringArmComponent->SetupAttachment(RootComponent);
	CameraComponent->SetupAttachment(SpringArmComponent);
}

// Called when the game starts or when spawned
void ASamurai::BeginPlay()
{
	Super::BeginPlay();
	SetUpPlayerInputData();
	SpawnWeapon();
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
	if (UEnhancedInputComponent*MyEnhancedInputComponent=Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (UInputAction*InputAction=GetInputAction(TEXT("LeftClick")))
		{
			MyEnhancedInputComponent->BindAction(InputAction,ETriggerEvent::Started,this,&ASamurai::LeftClick);
		}
		if (UInputAction*InputAction=GetInputAction(TEXT("RightClick")))
		{
			MyEnhancedInputComponent->BindAction(InputAction,ETriggerEvent::Triggered,this,&ASamurai::RightClick);
		}
		if (UInputAction*InputAction=GetInputAction(TEXT("Dodge")))
		{
			MyEnhancedInputComponent->BindAction(InputAction,ETriggerEvent::Started,this,&ASamurai::CreatureDodge);
		}
	}
}

UAbilitySystemComponent* ASamurai::GetAbilitySystemComponent() const
{
	AMainPlayerState* MainPlayerState=Cast<AMainPlayerState>(GetPlayerState());
	if (MainPlayerState)
	{
		return MainPlayerState->GetAbilitySystemComponent();
	}
	return nullptr;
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

UAttributeSet* ASamurai::GetAttributeSet() const
{
	AMainPlayerState* MainPlayerState=Cast<AMainPlayerState>(GetPlayerState());
	if (MainPlayerState)
	{
		return MainPlayerState->GetAttributeSet();
	}
	return nullptr;
}

FKey ASamurai::GetCustomKey(FName KeyEventName)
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

UInputAction* ASamurai::GetInputAction(FName KeyEventName)
{
	if (!PlayerInputDT)
	{
		PlayerInputDT=LoadObject<UDataTable>(this,TEXT("/Script/Engine.DataTable'/Game/Data/KeyMapping/DT_KeyMapping.DT_KeyMapping'"));
	}
	if (PlayerInputDT->GetRowMap().Contains(KeyEventName))
	{
		FKeyInfoHeader*KeyInfoHeader=reinterpret_cast<FKeyInfoHeader*>(PlayerInputDT->GetRowMap()[KeyEventName]);
		return KeyInfoHeader->InputAction;
	}
	return nullptr;
}

void ASamurai::SetUpPlayerInputData()
{
	PlayerPC=Cast<APlayerPC>(GetController());
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (!PlayerInputDT)
		{
			PlayerInputDT=LoadObject<UDataTable>(this,TEXT("/Script/Engine.DataTable'/Game/Data/KeyMapping/DT_KeyMapping.DT_KeyMapping'"));
		}
		if (!Imc_Player)
		{
			Imc_Player=LoadObject<UInputMappingContext>(this,TEXT("/Script/EnhancedInput.InputMappingContext'/Game/Enhanced/IMC_Player.IMC_Player'"));
		}
		Imc_Player->UnmapAll();
		/*AddAxisActionImc(TEXT("MoveForward"),EAxis::Y,false);
		AddAxisActionImc(TEXT("MoveBack"),EAxis::Y,true);
		AddAxisActionImc(TEXT("MoveRight"),EAxis::X,false);
		AddAxisActionImc(TEXT("MoveLeft"),EAxis::X,true);*/
		ADD_ACTION_IMC("LeftClick")
		ADD_ACTION_IMC("RightClick")
		ADD_ACTION_IMC("Dodge")
		UEnhancedInputLocalPlayerSubsystem* EnhancedInputLocalPlayerSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer());
		EnhancedInputLocalPlayerSubsystem->AddMappingContext(Imc_Player,0);
	}
}



void ASamurai::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	//存储玩家控制器
	if (!PlayerPC)
	PlayerPC = Cast<APlayerPC>(NewController);
	//服务器InitAbilityActorInfo
	if (!IsValid(GetAbilitySystemComponent())||!HasAuthority())return;
	GetAbilitySystemComponent()->InitAbilityActorInfo(GetPlayerState(),this);
	//广播AbilitySystemComponent已经初始化
	OnAscInitialize.Broadcast(GetAbilitySystemComponent(),GetAttributeSet());
	//赋予初始属性值和GE
	ApplyDefaultPassiveEffects();
	//赋予初始技能
	GiveStartUpAbilities();
}

void ASamurai::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	//客户端InitAbilityActorInfo
	if (!IsValid(GetAbilitySystemComponent()))
	{
		return;
	}
	GetAbilitySystemComponent()->InitAbilityActorInfo(GetPlayerState(),this);
	//广播AbilitySystemComponent已经初始化
	OnAscInitialize.Broadcast(GetAbilitySystemComponent(),GetAttributeSet());
}

//左键攻击逻辑
void ASamurai::LeftClick()
{
	FGameplayTagContainer TagContainer(GasRpcTags::GasRpcAbilitiesTags::Ability_Combat_LightAttack);
	GetAbilitySystemComponent()->TryActivateAbilitiesByTag(TagContainer,true);
}
//右键移动逻辑
void ASamurai::RightClick()
{
	if (GetCharacterMovement()->IsFalling())return;
	FHitResult HitResult;
	if(PlayerPC->HitResultUnderCursor(HitResult))
	{
		FVector TargetLocation = HitResult.Location;
		FVector SelfLocation = GetActorLocation();
		TargetLocation.Z=SelfLocation.Z;
		FVector Direction = TargetLocation-SelfLocation;
		if (Direction.SizeSquared()>10000)
		{
			AddMovementInput(Direction.GetSafeNormal(), 1.0f);
		}
	}
}

void ASamurai::CreatureDodge()
{
	FGameplayTagContainer TagContainer(GasRpcTags::GasRpcAbilitiesTags::Ability_Movement_Dodge);
	GetAbilitySystemComponent()->TryActivateAbilitiesByTag(TagContainer,true);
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


