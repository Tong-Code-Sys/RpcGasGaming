// Fill out your copyright notice in the Description page of Project Settings.


#include "ArmamentComponent.h"

#include "AbilitySystemComponent.h"
#include "GameplayEffectTypes.h"
#include "Components/CapsuleComponent.h"
#include "Microsoft/COMPointer.h"
#include "Net/UnrealNetwork.h"
#include "RpcGasGaming/Creature/CreatureBase.h"
#include "RpcGasGaming/GasCore/Information/CombatInformation.h"
#include "RpcGasGaming/GasFramework/AbilitySystemComponent/RpcGasAbilityComponent.h"
#include "RpcGasGaming/Item/Weapon/WeaponBase.h"
#include "RpcGasGaming/RpcGasLibrary/RpcGasFormulaLibrary.h"

// Sets default values for this component's properties
UArmamentComponent::UArmamentComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicated(true);
}

void UArmamentComponent::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ThisClass, EquippedWeapon);
}

void UArmamentComponent::HandleWeaponHitDetected(AWeaponBase* HitWeapon, AActor* HitActor)
{
	ACreatureBase* OwnerActor = Cast<ACreatureBase>(GetOwner());
	if (!OwnerActor || !OwnerActor->HasAuthority()||!HitWeapon || HitWeapon != EquippedWeapon||HitActorsThisSwing.Contains(HitActor)) return;
	URpcGasAbilityComponent* SourceASC = Cast<URpcGasAbilityComponent>(OwnerActor->GetAbilitySystemComponent());
	if (!SourceASC) return;
	URpcGasAbilityComponent* TargetASC = Cast<URpcGasAbilityComponent>(HitActor->FindComponentByClass<UAbilitySystemComponent>());
	if (!TargetASC)
	{
		ACreatureBase* PlayerActor = Cast<ACreatureBase>(HitActor);
		if (!PlayerActor) return;
		TargetASC = Cast<URpcGasAbilityComponent>(PlayerActor->GetAbilitySystemComponent());
		if (!TargetASC) return;
	}
	// 先加入，防止同一帧多次重复触发
	HitActorsThisSwing.Add(HitActor);
	FGameplayEffectContextHandle ContextHandle = SourceASC->MakeEffectContext();
	// 🔥 1. 拿到真正的 Context
	FRpcGasGameplayEffectContext* RpcGasContextHandle =
		static_cast<FRpcGasGameplayEffectContext*>(ContextHandle.Get());
	if (!RpcGasContextHandle)
	{
		UE_LOG(LogTemp,Error,TEXT("FailedToMakeOwnedContext!!!"))
		return;
	}
	ECalculateDirection Direction = URpcGasFormulaLibrary::CalculateDirection(HitActor->GetActorLocation(),OwnerActor->GetActorLocation(),HitActor->GetActorRotation());
	RpcGasContextHandle->HitDirection = Direction;
	ContextHandle.AddInstigator(OwnerActor, HitWeapon);
	ContextHandle.AddSourceObject(HitWeapon);
	FGameplayEffectSpecHandle SpecHandle = SourceASC->MakeOutgoingSpec(
		CommonDamageEffect,
		1.0f,
		ContextHandle
	);

	if (!SpecHandle.Data.IsValid()) return;
	SourceASC->ApplyGameplayEffectSpecToTarget(
		*SpecHandle.Data.Get(),
		TargetASC
	);
	
}

void UArmamentComponent::SpawnDefaultWeapon()
{
	ACreatureBase* OwnerActor = Cast<ACreatureBase>(GetOwner());
	//仅服务器生成武器
	if (!OwnerActor||!OwnerActor->HasAuthority()||!CreatureDataTable) return;
	FCreatureDefaultsSettings* Row = CreatureDataTable->FindRow<FCreatureDefaultsSettings>(OwnerActor->GetCreatureName(),TEXT("找不到对应单位"));
	if (!Row || !Row->Weapon) return;
	// 定义生成参数
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = OwnerActor;
	SpawnParams.Instigator = OwnerActor->GetInstigator();
	//无视碰撞，强制生成
	SpawnParams.SpawnCollisionHandlingOverride = 
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	// 生成武器
	AWeaponBase* SpawnedWeapon = GetWorld()->SpawnActor<AWeaponBase>(
			Row->Weapon,                    // 在蓝图选定的类
			FVector::ZeroVector,             // 生成位置
			FRotator::ZeroRotator,             // 生成旋转
			SpawnParams
	);
	if (!SpawnedWeapon)
	{
		UE_LOG(LogTemp, Warning, TEXT("SpawnDefaultWeapon failed: SpawnActor returned null"));
		return;
	}
	EquipWeapon(SpawnedWeapon, Row->WeaponSocketName);
}

void UArmamentComponent::EquipWeapon(AWeaponBase* NewWeapon, FName SocketName)
{
	ACreatureBase* OwnerActor = Cast<ACreatureBase>(GetOwner());
	if (!OwnerActor||!NewWeapon||!OwnerActor->HasAuthority()||EquippedWeapon==NewWeapon) return;
	if (EquippedWeapon)
	{
		UE_LOG(LogTemp,Error,TEXT("清理上一个武器"));
	}
	EquippedWeapon = NewWeapon;
	
	NewWeapon->OnWeaponHitDetected.AddUObject(this,&UArmamentComponent::HandleWeaponHitDetected);
	
	EquippedWeapon->SetOwner(OwnerActor);
	EquippedWeapon->SetInstigator(Cast<ACreatureBase>(OwnerActor));
	// 武器附加到角色的武器插槽
	EquippedWeapon->AttachToComponent(
				OwnerActor->GetMesh(), 
				FAttachmentTransformRules::SnapToTargetIncludingScale, 
				SocketName
	);
	OwnerActor->ForceNetUpdate();
	EquippedWeapon->ForceNetUpdate();
}


void UArmamentComponent::BeginWeaponHitDetection()
{
	AActor* OwnerActor = GetOwner();
	if (!OwnerActor||!OwnerActor->HasAuthority()) return;
	CleanUpWeaponAttack(); // 确保每次开始攻击前都清理上次的命中记录
	if (EquippedWeapon)
	{
		EquippedWeapon->SetWeaponHitDetectionEnabled(true);
	}
}

void UArmamentComponent::EndWeaponHitDetection()
{
	AActor* OwnerActor = GetOwner();
	if (!OwnerActor||!OwnerActor->HasAuthority()) return;
	CleanUpWeaponAttack();
}

void UArmamentComponent::CleanUpWeaponAttack()
{
	if (EquippedWeapon)
	{
		EquippedWeapon->SetWeaponHitDetectionEnabled(false);
	}
	HitActorsThisSwing.Reset();
}

// Called when the game starts
void UArmamentComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UArmamentComponent::DropEquippedWeapon(const FVector& ImpulseDirection)
{
	ACreatureBase* OwnerCreature = Cast<ACreatureBase>(GetOwner());
	
	if (!OwnerCreature || !OwnerCreature->HasAuthority()) return;
	
	if (!EquippedWeapon) return;

	AWeaponBase* WeaponToDrop = EquippedWeapon;

	// 1. 先关闭武器伤害碰撞，防止尸体掉落时武器还在打人
	WeaponToDrop->CollisionCapsule->SetCollisionProfileName(TEXT("NoCollision"));

	// 2. 清空本轮命中记录
	HitActorsThisSwing.Empty();

	// 3. 从角色手上脱离
	WeaponToDrop->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

	// 4. 清除持有关系
	WeaponToDrop->SetOwner(nullptr);
	WeaponToDrop->SetInstigator(nullptr);

	// 5. 设置为掉落状态
	WeaponToDrop->OnDroppedFromOwner(ImpulseDirection);

	// 6. 清空装备引用
	EquippedWeapon = nullptr;
}





