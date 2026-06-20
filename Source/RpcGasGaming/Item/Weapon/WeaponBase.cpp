// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponBase.h"

#include "Components/CapsuleComponent.h"
#include "AbilitySystemBlueprintLibrary.h"



// Sets default values
AWeaponBase::AWeaponBase()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	WeaponSkeletalMesh=CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponSkeletalMesh"));
	CollisionCapsule=CreateDefaultSubobject<UCapsuleComponent>(TEXT("CollisionCapsule"));
	CollisionCapsule->SetupAttachment(WeaponSkeletalMesh);
	CollisionCapsule->OnComponentBeginOverlap.AddDynamic(this, &AWeaponBase::OnWeaponCollisionBeginOverlap);
	WeaponSkeletalMesh->SetupAttachment(RootComponent);
	// 默认关闭碰撞，等 NotifyState 打开
	CollisionCapsule->SetCollisionProfileName(TEXT("NoCollision"));
	bReplicates = true;
}

// Called when the game starts or when spawned
void AWeaponBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void AWeaponBase::OnWeaponCollisionBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AActor* OwnerActor = GetOwner();
	if (!HasAuthority()||!OtherActor || OtherActor == this ||!OwnerActor||OtherActor == OwnerActor) return;
	
	OnWeaponHitDetected.Broadcast(this, OtherActor);
}

void AWeaponBase::SetWeaponHitDetectionEnabled(bool bEnabled)
{
	if (!CollisionCapsule)
	{
		return;
	}
	CollisionCapsule->SetCollisionProfileName(
		bEnabled ? TEXT("WeaponCollision") : TEXT("NoCollision")
	);
}


