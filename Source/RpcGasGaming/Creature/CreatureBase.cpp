// Fill out your copyright notice in the Description page of Project Settings.

#include "CreatureBase.h"
#include "AbilitySystemComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "RpcGasGaming/GasCore/Data/EnemyAIConfig.h"
#include "RpcGasGaming/GasFramework/AbilitySystemComponent/RpcGasAbilityComponent.h"
#include "RpcGasGaming/GasFramework/AttributeSet/RpcGasAttributeSet.h"
#include "RpcGasGaming/GasFramework/Components/ArmamentComponent.h"
#include "RpcGasGaming/GasFramework/Components/ComboComponent.h"
#include "RpcGasGaming/GasFramework/GamePlayTags/GasRpcTags.h"
#include "RpcGasGaming/RpcGasLibrary/RpcGasFormulaLibrary.h"


// Sets default values
ACreatureBase::ACreatureBase()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	MotionWarpingComponent=CreateDefaultSubobject<UMotionWarpingComponent>(TEXT("MotionWarpingComponent"));
	CreatureComboComponent=CreateDefaultSubobject<UComboComponent>(TEXT("CreatureComboComponent"));
	ArmamentComponent=CreateDefaultSubobject<UArmamentComponent>(TEXT("ArmamentComponent"));
}

void ACreatureBase::GiveStartUpAbilities()
{
	if (!IsValid(GetAbilitySystemComponent()))
	{
		return;
	}
	for(const auto& Ability:StartUpCreatureAbilities)
	{
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(Ability);
		GetAbilitySystemComponent()->GiveAbility(AbilitySpec);
	}
}

void ACreatureBase::ApplyDefaultPassiveEffects()
{
	URpcGasAbilityComponent* ASC = Cast<URpcGasAbilityComponent>(GetAbilitySystemComponent());
	if (!ASC)return;
	URpcGasAttributeSet* RpcGasAttributeSet = Cast<URpcGasAttributeSet>(GetAttributeSet());
	if (!IsValid(RpcGasAttributeSet)) return;
	for (auto Effect : DefaultPassiveEffects)
	{
	    //创建一个"效果上下文"，记录"谁发起了这个 GE"。
	    FGameplayEffectContextHandle ContextHandle = ASC->MakeEffectContext();
		if (!Effect) continue;
		FRpcGasGameplayEffectContext* RpcGasContextHandle =
		static_cast<FRpcGasGameplayEffectContext*>(ContextHandle.Get());
		if (!RpcGasContextHandle)
		{
			UE_LOG(LogTemp,Error,TEXT("FailedToMakeOwnedContext ! ! !"))
			return;
		}
		RpcGasContextHandle->HitDirection = ECalculateDirection::Forward;
		FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(
			Effect,
			RpcGasAttributeSet->GetCreatureLevel(),
			ContextHandle
		);
		if (!SpecHandle.Data.IsValid()) continue;
		ApplyAttributeDefaults(SpecHandle);
		ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	}
	// 标记已初始化并广播
	if (!RpcGasAttributeSet->bAttributesInitialized)
	{
		RpcGasAttributeSet->bAttributesInitialized = true;
		RpcGasAttributeSet->OnAttributesInitialized.Broadcast();
	}
	RpcGasAttributeSet->OnDamageTaken.AddUObject(this,&ACreatureBase::HandleDamageTaken);
	RpcGasAttributeSet->OnDeath.AddUObject(this,&ACreatureBase::HandleDeath);
}
void ACreatureBase::BeginPlay()
{
	Super::BeginPlay();
}
void ACreatureBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
UAbilitySystemComponent* ACreatureBase::GetAbilitySystemComponent() const
{
	return nullptr;
}
void ACreatureBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}


void ACreatureBase::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
}

void ACreatureBase::HandleDeath(float Damage,ECalculateDirection HitDirection,AActor* InstigatorActor)
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!HasAuthority()||!ASC||ASC->HasMatchingGameplayTag(GasRpcTags::GasRpcStateTags::State_Combat_Death)||!DeathStateEffect) return;

	// 1. 先应用死亡 GE，授予 State.Combat.Death，防止重复死亡
	FGameplayEffectContextHandle ContextHandle = ASC->MakeEffectContext();

	if (InstigatorActor)
	{
		ContextHandle.AddInstigator(InstigatorActor, InstigatorActor);
	}

	FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(
		DeathStateEffect,
		1.f,
		ContextHandle
	);
	if (SpecHandle.IsValid())
	{
		ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	}
	
	FGameplayTagContainer CancelTags;
	CancelTags.AddTag(GasRpcTags::GasRpcAbilitiesTags::Ability_Combat_LightAttack);
	CancelTags.AddTag(GasRpcTags::GasRpcAbilitiesTags::Ability_Movement_Dodge);
	CancelTags.AddTag(GasRpcTags::GasRpcAbilitiesTags::Ability_Combat_HitReact);
	ASC->CancelAbilities(&CancelTags);
	
	FVector ImpulseDirection = FVector::ZeroVector;

	if (InstigatorActor)
	{
		// 重点：自己 - 攻击者
		// 表示从攻击者打向自己，尸体往远离攻击者的方向飞
		ImpulseDirection = GetActorLocation() - InstigatorActor->GetActorLocation();
		ImpulseDirection.Z = 0.f;
	}

	if (ImpulseDirection.IsNearlyZero())
	{
		// fallback：没有攻击者时，再用 HitDirection 或自身朝向兜底
		ImpulseDirection = -GetActorForwardVector();
	}

	ImpulseDirection = ImpulseDirection.GetSafeNormal();
	if (ArmamentComponent)
	{
		ArmamentComponent->DropEquippedWeapon(ImpulseDirection);
	}
	// 再多播死亡表现
	Multicast_StartDeathRagdoll(ImpulseDirection, 1000.f);
}

void ACreatureBase::HandleDamageTaken(float Damage, ECalculateDirection HitDirection, AActor* InstigatorActor)
{
	LastHitDirection=HitDirection;
	UE_LOG(LogTemp,Error,TEXT("受到了 %f 点伤害，伤害来源：%s，攻击方向：%d"),Damage,InstigatorActor?*InstigatorActor->GetName():TEXT("未知"),(int)HitDirection)
	FGameplayTagContainer TagContainer(GasRpcTags::GasRpcStateTags::State_Combat_HitReact);
	GetAbilitySystemComponent()->TryActivateAbilitiesByTag(TagContainer,true);
}


FVector ACreatureBase::GetReturnLocation() const
{
	if (HomeInfo.bHasHomeInfo)
	{
		return HomeInfo.ReturnTransform.GetLocation();
	}
	return GetActorLocation();
}

FRotator ACreatureBase::GetReturnRotation() const
{
	if (HomeInfo.bHasHomeInfo)
	{
		return HomeInfo.ReturnTransform.GetRotation().Rotator();
	}
	return GetActorRotation();
}

FTransform ACreatureBase::GetReturnTransform() const
{
	if (HomeInfo.bHasHomeInfo)
	{
		return HomeInfo.ReturnTransform;
	}
	return GetActorTransform();
}

FVector ACreatureBase::GetPatrolCenterLocation() const
{
	if (HomeInfo.bHasHomeInfo)
	{
		return HomeInfo.PatrolCenterLocation;
	}
	return GetActorLocation();
}

    /*
	 * 调用来源：
	 *     BTTask_TurnToLocation
	 * 这个函数只做三件事：
	 *     1. 保存本次转身目标 PendingTurnTargetLocation
	 *     2. 激活 GA_Movement_TurnToLocation
	 *     3. 如果激活失败，清理 Pending 数据
	 * 真正的 RootMotion / MotionWarping / Montage 逻辑在 Ability 里。
	 */
bool ACreatureBase::RequestTurnToLocation(const FVector& TargetLocation)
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
		// 激活失败必须清理 Pending 目标。
		// 否则下一次转身 Ability 可能会读到旧目标点。
		ClearPendingTurnTargetLocation();
		return false;
	}
	return true;
}

void ACreatureBase::CancelTurnToLocation()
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

	// 即使没有找到 Tag，也要清理 Pending 数据。
	// 否则下一次转身可能读到旧目标。
	ClearPendingTurnTargetLocation();
}

void ACreatureBase::NotifyTurnToLocationFinished(bool bSucceeded)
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

bool ACreatureBase::GetPendingTurnTargetLocation(FVector& OutTargetLocation) const
{
	if (!bHasPendingTurnTargetLocation)
	{
		return false;
	}

	OutTargetLocation = PendingTurnTargetLocation;
	return true;
}

void ACreatureBase::ClearPendingTurnTargetLocation()
{
	PendingTurnTargetLocation = FVector::ZeroVector;
	bHasPendingTurnTargetLocation = false;
}

bool ACreatureBase::RequestAIAttack(const AActor* TargetActor) const 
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


void ACreatureBase::NotifyAttackFinished(bool bSucceeded)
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

void ACreatureBase::Multicast_UpdateMotionWarpingTarget_Implementation(FName WarpTargetName,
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

void ACreatureBase::Multicast_RemoveMotionWarpingTarget_Implementation(FName WarpTargetName)
{
	UMotionWarpingComponent* MotionWarpingComp =
		GetMotionWarpingComponent();

	if (!MotionWarpingComp)
	{
		return;
	}

	MotionWarpingComp->RemoveWarpTarget(WarpTargetName);
}

void ACreatureBase::SetHomeInfo(AActor* InHomeActor, const FTransform& InReturnTransform,
                                const FVector& InPatrolCenterLocation)
{
	HomeInfo.HomeActor = InHomeActor;
	HomeInfo.ReturnTransform = InReturnTransform;
	HomeInfo.PatrolCenterLocation = InPatrolCenterLocation;
	HomeInfo.bHasHomeInfo = true;
}

AActor* ACreatureBase::GetHomeActor() const
{
	return HomeInfo.HomeActor;
}

void ACreatureBase::Multicast_StartDeathRagdoll_Implementation(FVector_NetQuantizeNormal ImpulseDirection,
                                                               float ImpulseStrength)
{
	OnDeathForUI.Broadcast();
	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->StopMovementImmediately();
		MoveComp->DisableMovement();
	}

	if (UCapsuleComponent* Capsule = GetCapsuleComponent())
	{
		Capsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	USkeletalMeshComponent* MeshComp = GetMesh();
	if (!MeshComp)
	{
		return;
	}

	MeshComp->SetCollisionProfileName(TEXT("Ragdoll"));
	MeshComp->SetAllBodiesSimulatePhysics(true);
	MeshComp->SetSimulatePhysics(true);
	MeshComp->WakeAllRigidBodies();
	MeshComp->bBlendPhysics = true;

	const FVector FinalImpulse =
		ImpulseDirection.GetSafeNormal() * ImpulseStrength
		+ FVector(0.f, 0.f, 150.f);

	MeshComp->AddImpulse(FinalImpulse, NAME_None, true);
}



