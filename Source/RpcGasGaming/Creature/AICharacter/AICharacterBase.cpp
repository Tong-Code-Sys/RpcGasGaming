// Fill out your copyright notice in the Description page of Project Settings.


#include "AICharacterBase.h"

#include "AbilitySystemComponent.h"
#include "AIController.h"
#include "BrainComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "RpcGasGaming/ProjectCore/Data/EnemyAIConfig.h"


// Sets default values
AAICharacterBase::AAICharacterBase()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AAICharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void AAICharacterBase::SetHomeInfo(AActor* InHomeActor, const FTransform& InReturnTransform,
	const FVector& InPatrolCenterLocation)
{
	HomeInfo.HomeActor = InHomeActor;
	HomeInfo.ReturnTransform = InReturnTransform;
	HomeInfo.PatrolCenterLocation = InPatrolCenterLocation;
	HomeInfo.bHasHomeInfo = true;
}

AActor* AAICharacterBase::GetHomeActor() const
{
	return HomeInfo.HomeActor;
}

FVector AAICharacterBase::GetReturnLocation() const
{
	if (HomeInfo.bHasHomeInfo)
	{
		return HomeInfo.ReturnTransform.GetLocation();
	}
	return GetActorLocation();
}

FRotator AAICharacterBase::GetReturnRotation() const
{
	if (HomeInfo.bHasHomeInfo)
	{
		return HomeInfo.ReturnTransform.GetRotation().Rotator();
	}
	return GetActorRotation();
}

FTransform AAICharacterBase::GetReturnTransform() const
{
	if (HomeInfo.bHasHomeInfo)
	{
		return HomeInfo.ReturnTransform;
	}
	return GetActorTransform();
}

FVector AAICharacterBase::GetPatrolCenterLocation() const
{
	if (HomeInfo.bHasHomeInfo)
	{
		return HomeInfo.PatrolCenterLocation;
	}
	return GetActorLocation();
}

bool AAICharacterBase::RequestTurnToLocation(const FVector& TargetLocation)
{
	// AI 行为树只在服务器运行，所以转身请求也只允许服务器发起。
	if (!HasAuthority())
	{
		return false;
	}

	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC)
	{
		return false;
	}

	const UEnemyAIConfig* AIConfig = GetAIConfig();
	if (!AIConfig)
	{
		return false;
	}

	// 不同敌人可以通过 AIConfig 配置不同的转身 Ability。
	TSubclassOf<UGameplayAbility> TurnAbilityClass =
		AIConfig->TurnToLocationAbilityClass;

	if (!TurnAbilityClass)
	{
		return false;
	}

	// 必须先保存目标点，再激活 Ability。
	// 因为 Ability 激活后会立刻通过 GetPendingTurnTargetLocation() 读取这个值。
	PendingTurnTargetLocation = TargetLocation;
	bHasPendingTurnTargetLocation = true;

	// 尝试激活转身 Ability。
	const bool bActivated = ASC->TryActivateAbilityByClass(TurnAbilityClass);

	if (!bActivated)
	{
		ClearPendingTurnTargetLocation();
		return false;
	}
	
	return true;
}

void AAICharacterBase::CancelTurnToLocation()
{
	if (!HasAuthority())
	{
		return;
	}

	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC)
	{
		ClearPendingTurnTargetLocation();
		return;
	}

	// 取消转身 Ability。
	FGameplayTag TurnAbilityTag = FGameplayTag::RequestGameplayTag(
		TEXT("Ability.Movement.TurnToLocation"),
		false
	);

	if (TurnAbilityTag.IsValid())
	{
		FGameplayTagContainer CancelTags;
		CancelTags.AddTag(TurnAbilityTag);

		ASC->CancelAbilities(&CancelTags);
	}
	
	ClearPendingTurnTargetLocation();
}

void AAICharacterBase::NotifyTurnToLocationFinished(bool bSucceeded)
{
	// 这个通知主要服务于服务器上的行为树 Task。
	// 客户端不运行 AI 行为树，不需要广播这个委托。
	if (!HasAuthority())
	{
		return;
	}

	// 转身结束后，无论成功失败，都清理这次目标。
	ClearPendingTurnTargetLocation();

	// 通知正在等待的 BTTask_TurnToLocation。
	OnTurnToLocationFinished.Broadcast(bSucceeded);
}

bool AAICharacterBase::GetPendingTurnTargetLocation(FVector& OutTargetLocation) const
{
	if (!bHasPendingTurnTargetLocation)
	{
		return false;
	}
	OutTargetLocation = PendingTurnTargetLocation;
	return true;
}

void AAICharacterBase::ClearPendingTurnTargetLocation()
{
	PendingTurnTargetLocation = FVector::ZeroVector;
	bHasPendingTurnTargetLocation = false;
}

bool AAICharacterBase::RequestAIAttack(const AActor* TargetActor) const
{
	if (!HasAuthority()) return false;
	if (!TargetActor || !EnemyAIConfig) return false;

	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC) return false;

	const float Distance = FVector::Dist2D(
		GetActorLocation(),
		TargetActor->GetActorLocation()
	);

	const bool bUseLongAttack = Distance >= EnemyAIConfig->DashAttackDistance;

	const TSubclassOf<UGameplayAbility>& SelectedAbility =
		bUseLongAttack
			? EnemyAIConfig->AICommonAttackLong
			: EnemyAIConfig->AICommonAttackShort;
	
	if (!SelectedAbility)
	{
		return false;
	}
	return ASC->TryActivateAbilityByClass(SelectedAbility);
}

void AAICharacterBase::CancelAIAttack()
{
	if (!HasAuthority())
	{
		return;
	}

	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC)
	{
		return;
	}

	// 取消转身 Ability。
	FGameplayTag TurnAbilityTag = FGameplayTag::RequestGameplayTag(
		TEXT("Ability.Combat.AI.Attack"),
		false
	);

	if (TurnAbilityTag.IsValid())
	{
		FGameplayTagContainer CancelTags;
		CancelTags.AddTag(TurnAbilityTag);

		ASC->CancelAbilities(&CancelTags);
	}
}

void AAICharacterBase::NotifyAttackFinished(bool bSucceeded)
{
	// 这个通知主要服务于服务器上的行为树 Task。
	// 客户端不运行 AI 行为树，不需要广播这个委托。
	if (!HasAuthority())
	{
		return;
	}
	// 通知正在等待的 BTTask_TurnToLocation。
	OnAIAttackFinished.Broadcast(bSucceeded);
}

void AAICharacterBase::OnDeathStarted_Server()
{
	
	// 1. 通知正在等待的 AI 转身任务失败
	if (OnTurnToLocationFinished.IsBound())
	{
		OnTurnToLocationFinished.Broadcast(false);
		OnTurnToLocationFinished.Clear();
	}

	// 2. 通知正在等待的 AI 攻击任务失败
	if (OnAIAttackFinished.IsBound())
	{
		OnAIAttackFinished.Broadcast(false);
		OnAIAttackFinished.Clear();
	}

	// 3. 停止 AI 移动和行为树
	AAIController* AIController = Cast<AAIController>(GetController());
	if (!AIController)
	{
		return;
	}

	AIController->StopMovement();
	AIController->ClearFocus(EAIFocusPriority::Gameplay);

	if (UBehaviorTreeComponent* BTComponent = Cast<UBehaviorTreeComponent>(AIController->GetBrainComponent()))
	{
		UE_LOG(LogTemp,Error,TEXT("Stopping Behavior Tree for AI Character: %s"), *GetName());
		BTComponent->StopTree(EBTStopMode::Forced);
	}
	else if (UBrainComponent* BrainComponent = AIController->GetBrainComponent())
	{
		BrainComponent->StopLogic(TEXT("Enemy died"));
	}
}


void AAICharacterBase::Multicast_UpdateMotionWarpingTarget_Implementation(FName WarpTargetName,
                                                                          const FTransform& WarpTargetTransform)
{
	UMotionWarpingComponent* MotionWarpingComp =
		GetMotionWarpingComponent();

	if (!MotionWarpingComp)
	{
		return;
	}

	MotionWarpingComp->AddOrUpdateWarpTargetFromTransform(
		WarpTargetName,
		WarpTargetTransform
	);
}

void AAICharacterBase::Multicast_RemoveMotionWarpingTarget_Implementation(FName WarpTargetName)
{
	UMotionWarpingComponent* MotionWarpingComp =
		GetMotionWarpingComponent();

	if (!MotionWarpingComp)
	{
		return;
	}

	MotionWarpingComp->RemoveWarpTarget(WarpTargetName);
}




