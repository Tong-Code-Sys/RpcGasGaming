// Fill out your copyright notice in the Description page of Project Settings.


#include "ProjectileBase.h"

#include "AbilitySystemInterface.h"
#include "NiagaraFunctionLibrary.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"


// Sets default values
AProjectileBase::AProjectileBase()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bCanEverTick = false;

	// 碰撞球体，碰撞检测，绑定回调
	CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComponent"));
	SetRootComponent(CollisionComponent);

	// 移动组件
	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovementComponent->InitialSpeed = 1500.0f;
	ProjectileMovementComponent->MaxSpeed = 1500.0f;
	ProjectileMovementComponent->bRotationFollowsVelocity = true;
	ProjectileMovementComponent->ProjectileGravityScale = 0.0f;
	
	//Niagara组件
	NiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("NiagaraComponent"));
	NiagaraComponent->SetupAttachment(CollisionComponent);
	
	//碰撞通道
	CollisionComponent->SetCollisionProfileName(TEXT("MagicProjectile"));
	ProjectileMovementComponent->bSweepCollision = true;
	CollisionComponent->OnComponentHit.AddDynamic(this, &AProjectileBase::AProjectileBase::OnProjectileHit);
}

// Called when the game starts or when spawned
void AProjectileBase::BeginPlay()
{
	Super::BeginPlay();
	//碰撞后销毁或3.0s后销毁
	GetWorldTimerManager().SetTimer(SpawnDestroyedEffectTimer, this, &AProjectileBase::OnProjectileDestroyed, 3.0f, false);
}

// Called every frame
void AProjectileBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AProjectileBase::OnProjectileHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	FVector NormalImpulse, const FHitResult& Hit)
{
	// 忽略自己
	if (OtherActor == GetOwner() || OtherActor == this)
	{
		return;
	}
	// 情况1：碰到了敌人 → 施加伤害 GE
	if (IAbilitySystemInterface* ASCInterface = Cast<IAbilitySystemInterface>(OtherActor))
	{
		UAbilitySystemComponent* ASC = ASCInterface->GetAbilitySystemComponent();
		if (ASC)
		{
			// 施加伤害 GE
		}
	}
	UE_LOG(LogTemp,Error,TEXT("%s"),*OtherActor->GetName())
	GetWorldTimerManager().ClearTimer(SpawnDestroyedEffectTimer);
	SpawnHitEffect(); 
	Destroy();
}

void AProjectileBase::ApplyDamageToTarget(AActor* Target)
{
	
}

void AProjectileBase::SpawnHitEffect()
{
	if (HitNiagaraSystem)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(),
			HitNiagaraSystem,
			GetActorLocation(),
			GetActorRotation()
		);
	}
}

void AProjectileBase::OnProjectileDestroyed()
{
	SpawnHitEffect();
	Destroy();
}

