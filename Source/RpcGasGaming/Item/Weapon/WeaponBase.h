// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponBase.generated.h"

class AWeaponBase;
class UCapsuleComponent;

DECLARE_MULTICAST_DELEGATE_TwoParams(
	FOnWeaponHitDetectedSignature,
	AWeaponBase* Weapon,
	AActor* HitActor
);

UCLASS()
class RPCGASGAMING_API AWeaponBase : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AWeaponBase();
	UPROPERTY(EditAnywhere)
	USkeletalMeshComponent* WeaponSkeletalMesh;
	UPROPERTY(EditAnywhere)
	UCapsuleComponent* CollisionCapsule;
	void SetWeaponHitDetectionEnabled(bool bEnabled);
	//广播攻击检测
	FOnWeaponHitDetectedSignature OnWeaponHitDetected;
	//武器掉落
	UFUNCTION(NetMulticast, Reliable)
	void OnDroppedFromOwner(const FVector& ImpulseDirection);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	UFUNCTION()
	void OnWeaponCollisionBeginOverlap(UPrimitiveComponent* OverlappedComponent, 
							   AActor* OtherActor, 
							   UPrimitiveComponent* OtherComp, 
							   int32 OtherBodyIndex, 
							   bool bFromSweep, 
							   const FHitResult& SweepResult);
};
