// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponBase.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Components/CapsuleComponent.h"

#include "RpcGasGaming/Creature/CreatureBase.h"
#include "RpcGasGaming/GasFramework/AbilitySystemComponent/RpcGasAbilityComponent.h"
#include "RpcGasGaming/GasFramework/GamePlayTags/GasRpcTags.h"


// Sets default values
AWeaponBase::AWeaponBase()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	WeaponSkeletalMesh=CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponSkeletalMesh"));
	CollisionCapsule=CreateDefaultSubobject<UCapsuleComponent>(TEXT("CollisionCapsule"));
	CollisionCapsule->SetupAttachment(WeaponSkeletalMesh);
	CollisionCapsule->OnComponentBeginOverlap.AddDynamic(this, &AWeaponBase::OnWeaponCollisionBeginOverlap);
	WeaponSkeletalMesh->SetupAttachment(RootComponent);
	// 默认关闭碰撞，等 NotifyState 打开
	CollisionCapsule->SetCollisionProfileName(TEXT("NoCollision"));
}

// Called when the game starts or when spawned
void AWeaponBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void AWeaponBase::OnWeaponCollisionBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// 1. 基础过滤
	if (!OtherActor || OtherActor == GetOwner()||OtherActor==this) return;  // 不打自己
	ACreatureBase* OwnerCreature = Cast<ACreatureBase>(GetOwner());
	if (!OwnerCreature) return;
	if (!OtherActor->GetComponentByClass(URpcGasAbilityComponent::StaticClass()))return;
	FGameplayEventData PayLoad;
	PayLoad.Instigator = GetOwner();
	//UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(OtherActor,GasRpcTags::Events::Enemy::Event_Enemy_HitReact,PayLoad);
}

// Called every frame
void AWeaponBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

