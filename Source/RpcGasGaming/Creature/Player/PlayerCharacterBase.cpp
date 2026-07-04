// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacterBase.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"
#include "RpcGasGaming/RpcGasGaming.h"
#include "RpcGasGaming/GamePlayFramework/Controller/RpcGasPlayerController.h"
#include "RpcGasGaming/GamePlayFramework/PlayerState/MainPlayerState.h"
#include "RpcGasGaming/GasFramework/AttributeSet/RpcGasAttributeSet.h"
#include "RpcGasGaming/GasFramework/Components/ComboComponent.h"
#include "RpcGasGaming/GasFramework/GamePlayTags/GasRpcTags.h"
#include "RpcGasGaming/SaveGame/CustomKeySaveGame.h"
#include "RpcGasGaming/UMG/Mainmenu/KeySettingWidget.h"
#include "Samurai/Samurai.h"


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
APlayerCharacterBase::APlayerCharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;
	CameraComponent=CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	SpringArmComponent=CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComponent"));
	SpringArmComponent->SetupAttachment(RootComponent);
	CameraComponent->SetupAttachment(SpringArmComponent);
}

// Called when the game starts or when spawned
void APlayerCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	SetUpPlayerInputData();
}

// Called every frame
void APlayerCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void APlayerCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (UEnhancedInputComponent*MyEnhancedInputComponent=Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (UInputAction*InputAction=GetInputAction(TEXT("LeftClick")))
		{
			MyEnhancedInputComponent->BindAction(InputAction,ETriggerEvent::Started,this,&ThisClass::LeftClick);
		}
		if (UInputAction*InputAction=GetInputAction(TEXT("RightClick")))
		{
			MyEnhancedInputComponent->BindAction(InputAction,ETriggerEvent::Triggered,this,&ThisClass::RightClick);
		}
		if (UInputAction*InputAction=GetInputAction(TEXT("Dodge")))
		{
			MyEnhancedInputComponent->BindAction(InputAction,ETriggerEvent::Started,this,&ThisClass::CreatureDodge);
		}
	}
}

UAttributeSet* APlayerCharacterBase::GetAttributeSet() const
{
	AMainPlayerState* MainPlayerState=Cast<AMainPlayerState>(GetPlayerState());
	if (MainPlayerState)
	{
		return MainPlayerState->GetAttributeSet();
	}
	return nullptr;
}

UAbilitySystemComponent* APlayerCharacterBase::GetAbilitySystemComponent() const
{
	AMainPlayerState* MainPlayerState=Cast<AMainPlayerState>(GetPlayerState());
	if (MainPlayerState)
	{
		return MainPlayerState->GetAbilitySystemComponent();
	}
	return nullptr;
}

FKey APlayerCharacterBase::GetCustomKey(FName KeyEventName)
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

UInputAction* APlayerCharacterBase::GetInputAction(FName KeyEventName)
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

void APlayerCharacterBase::SetUpPlayerInputData()
{
	PlayerPC=Cast<ARpcGasPlayerController>(GetController());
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

void APlayerCharacterBase::OnRep_PlayerState()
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

void APlayerCharacterBase::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	//存储玩家控制器
	if (!PlayerPC)
		PlayerPC = Cast<ARpcGasPlayerController>(NewController);
	//服务器InitAbilityActorInfo
	if (!IsValid(GetAbilitySystemComponent())||!HasAuthority())return;
	GetAbilitySystemComponent()->InitAbilityActorInfo(GetPlayerState(),this);
	//广播AbilitySystemComponent已经初始化
	OnAscInitialize.Broadcast(GetAbilitySystemComponent(),GetAttributeSet());
	//赋予初始属性值和GE
	ApplyDefaultPassiveEffects();
	//赋予初始技能
	GiveStartUpAbilities();
	//生成默认武器
	ArmamentComponent->SpawnDefaultWeapon();
}

void APlayerCharacterBase::LeftClick()
{
	CreatureComboComponent->InputComboAttack();
}

void APlayerCharacterBase::RightClick()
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

void APlayerCharacterBase::CreatureDodge()
{
	FGameplayTagContainer TagContainer(GasRpcTags::GasRpcAbilitiesTags::Ability_Movement_Dodge);
	GetAbilitySystemComponent()->TryActivateAbilitiesByTag(TagContainer,true);
}

