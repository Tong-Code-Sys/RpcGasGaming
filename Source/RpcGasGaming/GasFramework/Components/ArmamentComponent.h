// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ArmamentComponent.generated.h"


class UGameplayEffect;
class AWeaponBase;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RPCGASGAMING_API UArmamentComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UArmamentComponent();
	//生成初始表中的默认武器
	void SpawnDefaultWeapon();
	//装备武器
	void EquipWeapon(AWeaponBase* NewWeapon, FName SocketName);
	//服务器生成武器，客户端复制
	UFUNCTION()
	void OnRep_EquippedWeapon(){};
	//开始攻击
	void BeginWeaponHitDetection();
	//结束攻击
	void EndWeaponHitDetection();
	//清理武器攻击结束
	void CleanUpWeaponAttack();
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	//攻击绑定函数
	void HandleWeaponHitDetected(AWeaponBase* HitWeapon,AActor* HitActor);
	
private:
	UPROPERTY(Replicated=true,ReplicatedUsing = OnRep_EquippedWeapon)
	TObjectPtr<AWeaponBase> EquippedWeapon;
	UPROPERTY()
	TSet<AActor*> HitActorsThisSwing;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UGameplayEffect>CommonDamageEffect;
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	UPROPERTY(EditAnywhere, Category = "GAS|DataTable")
	UDataTable* CreatureDataTable;
public:
	AWeaponBase* GetEquippedWeapon() const { return EquippedWeapon; }
	//武器掉落
	void DropEquippedWeapon(const FVector& ImpulseDirection);
};
