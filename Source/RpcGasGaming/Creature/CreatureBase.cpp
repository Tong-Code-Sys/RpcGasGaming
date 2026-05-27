// Fill out your copyright notice in the Description page of Project Settings.

#include "CreatureBase.h"
#include "AbilitySystemComponent.h"
#include "RpcGasGaming/Combat/CombatInformation.h"
#include "RpcGasGaming/GasFramework/AttributeSet/RpcGasAttributeSet.h"
#include "RpcGasGaming/Item/Weapon/WeaponBase.h"

// Sets default values
ACreatureBase::ACreatureBase()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	MotionWarpingComponent=CreateDefaultSubobject<UMotionWarpingComponent>(TEXT("MotionWarpingComponent"));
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

void ACreatureBase::ApplyDefaultPassiveEffects()
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC) return;
	URpcGasAttributeSet* RpcGasAttributeSet = Cast<URpcGasAttributeSet>(GetAttributeSet());
	if (!IsValid(RpcGasAttributeSet)) return;
	UE_LOG(LogTemp,Error,TEXT("HasAttribute"))
	//创建一个"效果上下文"，记录"谁发起了这个 GE"。
	FGameplayEffectContextHandle ContextHandle = ASC->MakeEffectContext();
	for (auto Effect : DefaultPassiveEffects)
	{
		if (!Effect) continue;
		FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(
			Effect,
			RpcGasAttributeSet->GetCreatureLevel(),
			ContextHandle
		);
		if (!SpecHandle.Data.IsValid()) continue;
		ApplyAttributeDefaults(SpecHandle);
		ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	}
	// 标记已初始化并广播
	if (!RpcGasAttributeSet->bAttributesInitialized)
	{
		RpcGasAttributeSet->bAttributesInitialized = true;
		RpcGasAttributeSet->OnAttributesInitialized.Broadcast();
	}
	/*if (!IsValid(DefaultPassiveEffects))return;
	// 1. 创建上下文：谁发起的初始化
	FGameplayEffectContextHandle ContextHandle = GetAbilitySystemComponent()->MakeEffectContext();
	// 2. 用角色等级创建 GE 实例
	if (!GetAttributeSet())return;
	URpcGasAttributeSet* Attribute = Cast<URpcGasAttributeSet>(GetAttributeSet());
	if (!IsValid(Attribute))return;
	FGameplayEffectSpecHandle SpecHandle = GetAbilitySystemComponent()->MakeOutgoingSpec
		(DefaultPassiveEffects,
			Attribute->GetCreatureLevel(),
			ContextHandle);
	// 3. 子类填入各自的初始属性值
	if (!SpecHandle.Data.IsValid()) return; 
	ApplyAttributeDefaults(SpecHandle);
	// 4.应用 - 注意：必须具有服务器权限才能执行（服务器或单机）
	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	// 5. 将初始化bAttributesInitialized值改为真，同时判断后广播已经初始化
	if (IsValid(GetAttributeSet()))
	{
		if (!Attribute->bAttributesInitialized)
		{
			Attribute->bAttributesInitialized=true;
			Attribute->OnAttributesInitialized.Broadcast();
		}
	}*/
}

void ACreatureBase::BeginPlay()
{
	Super::BeginPlay();
	
}
void ACreatureBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
void ACreatureBase::SpawnWeapon()
{
	if (!CreatureDataTable)
	{
		CreatureDataTable=LoadObject<UDataTable>(this,TEXT("/Script/Engine.DataTable'/Game/Data/InitCreatureDefaults/DT_CreatureDefaults.DT_CreatureDefaults'"));
	}
	FCreatureDefaultsSettings* Row = CreatureDataTable->FindRow<FCreatureDefaultsSettings>(CreatureName,TEXT("找不到对应单位"));
	if (!Row) return;
	if (Row->Weapon)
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
			Row->Weapon,                    // 在蓝图选定的类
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
				Row->WeaponSocketName
			);
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("WeaponClass is not set!"));
	}
}

UAbilitySystemComponent* ACreatureBase::GetAbilitySystemComponent() const
{
	return nullptr;
}
void ACreatureBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}
