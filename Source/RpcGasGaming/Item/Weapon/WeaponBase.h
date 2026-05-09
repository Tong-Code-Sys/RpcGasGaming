// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponBase.generated.h"

class UCapsuleComponent;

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

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
