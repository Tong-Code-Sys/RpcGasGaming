// Fill out your copyright notice in the Description page of Project Settings.


#include "CreatureBase.h"
#include "AbilitySystemComponent.h"
#include "RpcGasGaming/Item/Weapon/WeaponBase.h"


// Sets default values
ACreatureBase::ACreatureBase()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	MotionWarpingComponent=CreateDefaultSubobject<UMotionWarpingComponent>(TEXT("MotionWarpingComponent"));
}

UAbilitySystemComponent* ACreatureBase::GetAbilitySystemComponent() const
{
	return nullptr;
}

// Called when the game starts or when spawned
void ACreatureBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void ACreatureBase::LeftClick()
{
	
}

void ACreatureBase::RightClick()
{
	
}

// Called every frame
void ACreatureBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void ACreatureBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void ACreatureBase::SpawnWeapon(FName WeaponSocketName)
{
	// 检查是否设置了武器类
	if (WeaponClass)
	{
		// 定义生成参数
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = GetInstigator();
		//无视碰撞，强制生成
		SpawnParams.SpawnCollisionHandlingOverride = 
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		// 生成武器
		UsingWeapon = GetWorld()->SpawnActor<AWeaponBase>(
			WeaponClass,                    // 在蓝图选定的类
			GetActorLocation(),             // 生成位置
			GetActorRotation(),             // 生成旋转
			SpawnParams
		);
		// 武器挂载
		if (UsingWeapon)
		{
			// 例如附加到角色的武器插槽
			UsingWeapon->AttachToComponent(
				GetMesh(), 
				FAttachmentTransformRules::SnapToTargetIncludingScale, 
				WeaponSocketName
			);
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("WeaponClass is not set!"));
	}
}

void ACreatureBase::ActiveAbility(const FGameplayTag& AbilityTag) const
{
	UAbilitySystemComponent* Asc=GetAbilitySystemComponent();
	if (!IsValid(Asc))
	{
		return;
	}
	Asc->TryActivateAbilitiesByTag(AbilityTag.GetSingleTagContainer());
}

void ACreatureBase::GiveStartUpAbilities()
{
	if (!IsValid(GetAbilitySystemComponent()))
	{
		return;
	}
	for(const auto& Ability:StartUpCreatureAbilities)
	{
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(Ability);
		GetAbilitySystemComponent()->GiveAbility(AbilitySpec);
	}
}

void ACreatureBase::ComboAttack()
{
	
}

