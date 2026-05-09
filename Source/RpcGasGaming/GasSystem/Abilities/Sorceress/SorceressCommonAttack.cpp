// Fill out your copyright notice in the Description page of Project Settings.


#include "SorceressCommonAttack.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h" 
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "RpcGasGaming/Creature/Sorceress/Sorceress.h"
#include "RpcGasGaming/GasSystem/GamePlayTags/GasRpcTags.h"
#include "RpcGasGaming/Item/Projectile/ProjectileBase.h"

void USorceressCommonAttack::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                             const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                             const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}

void USorceressCommonAttack::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void USorceressCommonAttack::OnAnimationEventReceived(FGameplayEventData Payload)
{
	ASorceress* AvatarActor = Cast<ASorceress>(GetAvatarActorFromActorInfo());
	//判断AvatarActor是否还在
	if (!AvatarActor)
	{
		UE_LOG(LogTemp, Error, TEXT("Avatar is null"));
		return;
	}
	//生成的坐标和旋转
	FVector SpawnLocation = AvatarActor->GetMesh()->GetSocketLocation(TEXT("SorceressCommonAttack"));
	FRotator SpawnRotation = AvatarActor->GetActorForwardVector().Rotation();
	AProjectileBase* Projectile = GetWorld()->SpawnActorDeferred<AProjectileBase>(ProjectileClass,FTransform(SpawnRotation,SpawnLocation),AvatarActor,Cast<APawn>(AvatarActor),ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
	switch (ProjectileTargetType)
	{
	case EProjectileTargetType::None:
		{
			//生成子弹
			Projectile->FinishSpawning(FTransform(SpawnRotation, SpawnLocation));
			break;
		}
	case EProjectileTargetType::Location:
		{
			// 1. 在目标坐标生成一个隐形 Actor 作为追踪点
			AActor* HomingTarget = GetWorld()->SpawnActor<AActor>(AActor::StaticClass(),TargetHitLocation,FRotator::ZeroRotator,FActorSpawnParameters());
			if (HomingTarget)
			{
				//设置RootComponent
				USceneComponent* RootComp = NewObject<USceneComponent>(HomingTarget, TEXT("RootComponent"));
				RootComp->RegisterComponent();
				HomingTarget->SetRootComponent(RootComp);
				RootComp->SetWorldLocation(TargetHitLocation);
				
				// 隐藏它
				HomingTarget->SetActorHiddenInGame(true);
				HomingTarget->SetActorEnableCollision(false);
				HomingTarget->SetLifeSpan(3.0f); 
			
				// 2. 启用追踪，追这个隐形目标
				Projectile->GetProjectileMovementComponent()->bIsHomingProjectile = true;
				Projectile->GetProjectileMovementComponent()->HomingTargetComponent = HomingTarget->GetRootComponent();
				Projectile->GetProjectileMovementComponent()->HomingAccelerationMagnitude = 19000.0f;
				Projectile->GetCollisionComponent()->IgnoreActorWhenMoving(AvatarActor, true);
				Projectile->FinishSpawning(FTransform(SpawnRotation, SpawnLocation));
			}
			break;
		}
	case EProjectileTargetType::Enemy:
		{
			// 取出检测到的的那个敌人
			AActor* TargetActor = nullptr;
			if (CachedTargetData.Num() > 0)
			{
				TArray<TWeakObjectPtr<AActor>> WeakActors = CachedTargetData.Get(0)->GetActors();
				if (WeakActors.Num() > 0)
				{
					TargetActor = WeakActors[0].Get();  // 你存的唯一一个
				}
			}
			// 再用TargetActor设置飞弹追踪
			if (IsValid(TargetActor))
			{
				Projectile->GetProjectileMovementComponent()->bIsHomingProjectile = true;
				Projectile->GetProjectileMovementComponent()->HomingTargetComponent = TargetActor->GetRootComponent();
				Projectile->GetProjectileMovementComponent()->HomingAccelerationMagnitude = 19000.0f;
				Projectile->GetCollisionComponent()->IgnoreActorWhenMoving(AvatarActor, true);
				Projectile->FinishSpawning(FTransform(SpawnRotation, SpawnLocation));
			}
		}
		break;
	default:
		break;
	}
}

void USorceressCommonAttack::OnPreActivate(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	ASorceress* Sorceress = Cast <ASorceress> ( ActorInfo -> AvatarActor);
	if (!Sorceress)
	{
		return;
	}
	FUnderCursorHitResult* UnderCursorHitResult=Sorceress->GetHitResultUnderCursor();
	if(UnderCursorHitResult->bHit&&UnderCursorHitResult->HitResult.bBlockingHit)
	{
		//命中任何物体，计算角色旋转值
		FVector Direction = UnderCursorHitResult->HitResult.Location-Sorceress->GetActorLocation();
		Direction.Z = 0.0f;
		//旋转向目标方向
		Sorceress->GetMotionWarpingComponent()->AddOrUpdateWarpTargetFromLocationAndRotation(TEXT("SorceressCommonAttack"),Sorceress->GetActorLocation(),Direction.Rotation());
		if(ACreatureBase*CreatureBase=Cast<ACreatureBase>(UnderCursorHitResult->HitResult.GetActor()))
		{
			ProjectileTargetType=EProjectileTargetType::Enemy;
			//如果检测到生物，将其放入到CachedTargetData中
			FGameplayAbilityTargetData_ActorArray* CreatureActor = new FGameplayAbilityTargetData_ActorArray();
			CreatureActor->TargetActorArray.Add(CreatureBase);
			CachedTargetData.Add(CreatureActor);
		}
		else
		{
			ProjectileTargetType=EProjectileTargetType::Location;
			TargetHitLocation=UnderCursorHitResult->HitResult.Location;
		}
	}
	else
	{
		ProjectileTargetType=EProjectileTargetType::None;
		//没命中任何物体不旋转角色
		Sorceress->GetMotionWarpingComponent()->AddOrUpdateWarpTargetFromLocationAndRotation(TEXT("SorceressCommonAttack"),Sorceress->GetActorLocation(),Sorceress->GetActorRotation());
	}
}

FGameplayTag USorceressCommonAttack::GetAnimationEventTag() const
{
	return GasRpcTags::GasRpcAbilities::Event_Attack_CommonAttack;
}
