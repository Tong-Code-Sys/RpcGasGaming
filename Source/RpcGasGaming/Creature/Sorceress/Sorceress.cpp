// Fill out your copyright notice in the Description page of Project Settings.


#include "Sorceress.h"

#include "AbilitySystemComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Kismet/GameplayStatics.h"
#include "RpcGasGaming/RpcGasGaming.h"
#include "RpcGasGaming/SaveGame/CustomKeySaveGame.h"
#include "RpcGasGaming/UMG/Mainmenu/KeySettingWidget.h"
#include "InputMappingContext.h"
#include "RpcGasGaming/GamePlay/MainPlayerState.h"
#include "RpcGasGaming/GamePlay/PlayerPC.h"
#include "RpcGasGaming/GasSystem/GamePlayTags/GasRpcTags.h"
#define ADD_ACTION_IMC(EventName) if (PlayerInputDT->GetRowMap().Contains(TEXT(EventName)))\
			{\
				FKeyInfoHeader* KeyInfoHeader=reinterpret_cast<FKeyInfoHeader*>(PlayerInputDT->GetRowMap()[TEXT(EventName)]);\
				FKey Key = GetCustomKey(TEXT(EventName));\
					{\
					if (!Key.IsValid())\
					{\
						Key=KeyInfoHeader->DefaultKey;\
					}\
					IMC_Player->MapKey(KeyInfoHeader->InputAction,Key);\
					}\
			}

// Sets default values
ASorceress::ASorceress()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	CameraComponent=CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	SpringArmComponent=CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComponent"));
	SpringArmComponent->SetupAttachment(RootComponent);
	CameraComponent->SetupAttachment(SpringArmComponent);

}

// Called when the game starts or when spawned
void ASorceress::BeginPlay()
{
	Super::BeginPlay();
	SetUpPlayerInputData();
}

// Called every frame
void ASorceress::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void ASorceress::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (UEnhancedInputComponent*MyEnhancedInputComponent=Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (UInputAction*InputAction=GetInputAction(TEXT("CommonAttack")))
		{
			MyEnhancedInputComponent->BindAction(InputAction,ETriggerEvent::Started,this,&ASorceress::LeftClick);
		}
		if (UInputAction*InputAction=GetInputAction(TEXT("MoveForward")))
		{
			MyEnhancedInputComponent->BindAction(InputAction,ETriggerEvent::Triggered,this,&ASorceress::Move);
		}
		if (UInputAction*InputAction=GetInputAction(TEXT("RightClick")))
		{
			MyEnhancedInputComponent->BindAction(InputAction,ETriggerEvent::Triggered,this,&ASorceress::RightClick);
		}
	}
}

UAbilitySystemComponent* ASorceress::GetAbilitySystemComponent() const
{
	AMainPlayerState* MainPlayerState=Cast<AMainPlayerState>(GetPlayerState());
	if (MainPlayerState)
	{
		return MainPlayerState->GetAbilitySystemComponent();
	}
	return nullptr;
}

void ASorceress::SetUpPlayerInputData()
{
	PlayerPC=Cast<APlayerPC>(GetController());
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (!PlayerInputDT)
		{
			PlayerInputDT=LoadObject<UDataTable>(this,TEXT("/Script/Engine.DataTable'/Game/Data/KeyMapping/DT_KeyMapping.DT_KeyMapping'"));
		}
		if (!IMC_Player)
		{
			IMC_Player=LoadObject<UInputMappingContext>(this,TEXT("/Script/EnhancedInput.InputMappingContext'/Game/Enhanced/IMC_Player.IMC_Player'"));
		}
		IMC_Player->UnmapAll();
		AddAxisActionImc(TEXT("MoveForward"),EAxis::Y,false);
		AddAxisActionImc(TEXT("MoveBack"),EAxis::Y,true);
		AddAxisActionImc(TEXT("MoveRight"),EAxis::X,false);
		AddAxisActionImc(TEXT("MoveLeft"),EAxis::X,true);
		ADD_ACTION_IMC("CommonAttack")
		ADD_ACTION_IMC("RightClick")
		UEnhancedInputLocalPlayerSubsystem* EnhancedInputLocalPlayerSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer());
		EnhancedInputLocalPlayerSubsystem->AddMappingContext(IMC_Player,0);
	}
}

FKey ASorceress::GetCustomKey(FName KeyEventName)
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

UInputAction* ASorceress::GetInputAction(FName KeyEventName)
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

void ASorceress::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	//存储玩家控制器
	PlayerPC = Cast<APlayerPC>(NewController);
	if (!IsValid(GetAbilitySystemComponent())||!HasAuthority())
	{
		return;
	}
	GetAbilitySystemComponent()->InitAbilityActorInfo(GetPlayerState(),this);
	GiveStartUpAbilities();
}

void ASorceress::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	if (!IsValid(GetAbilitySystemComponent()))
	{
		return;
	}
	GetAbilitySystemComponent()->InitAbilityActorInfo(GetPlayerState(),this);
}

FUnderCursorHitResult* ASorceress::GetHitResultUnderCursor()
{
	CachedCursorHit.bHit=PlayerPC->GetHitResultUnderCursor(ECollisionChannel::ECC_GameTraceChannel1,false,CachedCursorHit.HitResult);
	return &CachedCursorHit;
}


void ASorceress::RightClick()
{
	GetHitResultUnderCursor();
	if (!(CachedCursorHit.bHit&&CachedCursorHit.HitResult.bBlockingHit))
	{
		//提示无法到达
		return;
	}
	FVector TargetLocation = CachedCursorHit.HitResult.Location;
	FVector SelfLocation = GetActorLocation();
	TargetLocation.Z=SelfLocation.Z;
	FVector Direction = TargetLocation-SelfLocation;
	if (Direction.SizeSquared()>10000)
	{
		AddMovementInput(Direction.GetSafeNormal(), 1.0f);
	}
}

void ASorceress::Move(const FInputActionValue& InputActionValue)
{
	FVector2D Value = InputActionValue.Get<FVector2D>();
    
	// 获取控制器的旋转（这个值由鼠标/右摇杆决定）
	FRotator ControlRotation = GetControlRotation();
    
	FQuat Quat=ControlRotation.Quaternion();
   
	AddMovementInput(Quat.GetForwardVector(), Value.Y);
	AddMovementInput(Quat.GetRightVector(), Value.X); 
}

void ASorceress::AddAxisActionImc(FName KeyEventName, EAxis::Type Axis, bool Negate)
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
			FEnhancedActionKeyMapping& KeyMapping=IMC_Player->MapKey(KeyInfoHeader->InputAction,Key);
			if (Negate)
			{
				KeyMapping.Modifiers.Add(NewObject<UInputModifierNegate>(IMC_Player));
			}
			if (Axis==EAxis::Y)
			{
				KeyMapping.Modifiers.Add(NewObject<UInputModifierSwizzleAxis>(IMC_Player));
			}
		}
	}
}

void ASorceress::LeftClick()
{
	
}

