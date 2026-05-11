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
#include "RpcGasGaming/Component/RpcGasAttributeSet.h"
#include "RpcGasGaming/GamePlay/MainPlayerState.h"
#include "RpcGasGaming/GamePlay/PlayerPC.h"
#include "RpcGasGaming/GasSystem/GamePlayTags/GasRpcTags.h"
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
	SpawnWeapon(TEXT("Katana"));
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
		UEnhancedInputLocalPlayerSubsystem* EnhancedInputLocalPlayerSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer());
		EnhancedInputLocalPlayerSubsystem->AddMappingContext(Imc_Player,0);
	}
}

void ASamurai::SpawnWeapon(FName WeaponSocketName)
{
	Super::SpawnWeapon(WeaponSocketName);
}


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
	//赋予初始技能
	GiveStartUpAbilities();
	//赋予初始属性值
	InitializeAttribute();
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

void ASamurai::LeftClick()
{
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		// 打印当前角色身上所有标签
		FGameplayTagContainer OwnedTags;
		ASC->GetOwnedGameplayTags(OwnedTags);
		if (!ASC->HasMatchingGameplayTag(GasRpcTags::GasRpcAbilities::Ability_ComboAttack_ComboWindow)&&!ASC->HasMatchingGameplayTag(GasRpcTags::GasRpcAbilities::Ability_ComboAttack_One))
		{
			// 角色身上没有任意一个 ComboAttack 相关标签
			FGameplayTagContainer MyContainer(FGameplayTag::RequestGameplayTag(FName("Ability.ComboAttack.One")));
			ASC->TryActivateAbilitiesByTag(MyContainer);
		}
		else
		{
			if (ASC->HasMatchingGameplayTag(GasRpcTags::GasRpcAbilities::Ability_ComboAttack_ComboWindow))
			{
				ASC->RemoveLooseGameplayTag(GasRpcTags::GasRpcAbilities::Ability_ComboAttack_ComboWindow);
			}
			if (ASC->HasMatchingGameplayTag(GasRpcTags::GasRpcAbilities::Ability_ComboAttack_One))
			{
				FGameplayTagContainer MyContainer(FGameplayTag::RequestGameplayTag(FName("Ability.ComboAttack.Two")));
				ASC->TryActivateAbilitiesByTag(MyContainer);
			}
			else if (ASC->HasMatchingGameplayTag(GasRpcTags::GasRpcAbilities::Ability_ComboAttack_Two))
			{
				FGameplayTagContainer MyContainer(FGameplayTag::RequestGameplayTag(FName("Ability.ComboAttack.Three")));
				ASC->TryActivateAbilitiesByTag(MyContainer);
			}
			else if (ASC->HasMatchingGameplayTag(GasRpcTags::GasRpcAbilities::Ability_ComboAttack_Three))
			{
				FGameplayTagContainer MyContainer(FGameplayTag::RequestGameplayTag(FName("Ability.ComboAttack.Four")));
				ASC->TryActivateAbilitiesByTag(MyContainer);
			}
		}
	}
}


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

