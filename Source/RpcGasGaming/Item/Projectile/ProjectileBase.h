// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectTypes.h"
#include "GameFramework/Actor.h"
#include "NiagaraComponent.h"
#include "ProjectileBase.generated.h"

class UGameplayEffect;
class UProjectileMovementComponent;
class USphereComponent;

UCLASS()
class RPCGASGAMING_API AProjectileBase : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AProjectileBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	UProjectileMovementComponent* GetProjectileMovementComponent()const{return ProjectileMovementComponent;}
	USphereComponent* GetCollisionComponent()const{return CollisionComponent;}
	
protected:
	// ---- 组件 ----
	//碰撞检测组件
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USphereComponent* CollisionComponent;
	//发射组件
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UProjectileMovementComponent* ProjectileMovementComponent;
	//粒子组件
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UNiagaraComponent* NiagaraComponent; 
	// ---- 可配置属性 ----
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Damage")
	TSubclassOf<UGameplayEffect> DamageEffectClass;
	//伤害
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Damage")
	float BaseDamage = 10.0f;
	// 存储从技能传来的 GE Spec Handle（等级已注入）
	FGameplayEffectSpecHandle DamageEffectSpecHandle;
	// ---- 命中逻辑(回调函数) ----
	UFUNCTION()
	void OnProjectileHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, 
						 UPrimitiveComponent* OtherComp, FVector NormalImpulse, 
						 const FHitResult& Hit);
	//伤害函数
	void ApplyDamageToTarget(AActor* Target);
	//击中Niagara
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UNiagaraSystem* HitNiagaraSystem;
	//击中函数
	void SpawnHitEffect();
	//LifeSpan定时器
	FTimerHandle SpawnDestroyedEffectTimer;
	//抛射物摧毁
	void OnProjectileDestroyed();
};
