// Fill out your copyright notice in the Description page of Project Settings.


#include "CreatureBase.h"
#include "AbilitySystemComponent.h"
#include "RpcGasGaming/Component/RpcGasAttributeSet.h"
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

void ACreatureBase::InitializeAttribute() const
{
	// ==========================================
	// 断言：初始属性 GE 必须在蓝图子类中配置
	// 如果忘记设置，游戏会在这里报错并提示，方便调试
	// ==========================================
	checkf(IsValid(InitializeAttributeEffect),TEXT("InitializeAttributeEffectNotSet"))
	// ==========================================
	// 1. 创建效果上下文
	
	// - 记录"这次属性修改是谁发起的"（Instigator 等）
	// - 初始属性是角色自己给自己的，所以用默认上下文即可
	// ==========================================
	FGameplayEffectContextHandle ContextHandle = GetAbilitySystemComponent()->MakeEffectContext();
	// ==========================================
	// 2. 把 GE 蓝图类实例化成 Spec
	// - MakeOutgoingSpec：用 GE 类模板创建一个可应用的具体效果
	// - 参数：GE类、等级(1.0)、上下文
	// - SpecHandle 现在包含了 GE 里配置的所有 Modifier 数值
	// ==========================================
	FGameplayEffectSpecHandle SpecHandle = GetAbilitySystemComponent()->MakeOutgoingSpec(InitializeAttributeEffect,1.f,ContextHandle);
	// ==========================================
	// 3. 应用 Spec 到自己身上
	// - ApplyGameplayEffectSpecToSelf：执行属性修改
	// - *SpecHandle.Data.Get()：从 Handle 里取出实际 Spec 对象
	// - 这一步后，CurrentHealth、MaxHealth 等属性就被赋予了初始值
	// - 注意：必须具有服务器权限才能执行（服务器或单机）
	// ==========================================
	FActiveGameplayEffectHandle Handle=GetAbilitySystemComponent()->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	// 4. 将初始化bAttributesInitialized值改为真，同时判断后广播已经初始化
	if (IsValid(GetAttributeSet())&&Handle.IsValid())
	{
		URpcGasAttributeSet*Attribute=Cast<URpcGasAttributeSet>(GetAttributeSet());
		if (!Attribute->bAttributesInitialized)
		{
			Attribute->bAttributesInitialized=true;
			Attribute->OnAttributesInitialized.Broadcast();
		}
	}
}

void ACreatureBase::ComboAttack()
{
	
}

