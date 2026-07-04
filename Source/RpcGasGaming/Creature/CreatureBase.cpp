// Fill out your copyright notice in the Description page of Project Settings.

#include "CreatureBase.h"
#include "AbilitySystemComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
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
	CancelTags.AddTag(GasRpcTags::GasRpcAbilitiesTags::Ability_Combat_AI_Attack);
	CancelTags.AddTag(GasRpcTags::GasRpcAbilitiesTags::Ability_Movement_Dodge);
	CancelTags.AddTag(GasRpcTags::GasRpcAbilitiesTags::Ability_Combat_HitReact);
	CancelTags.AddTag(GasRpcTags::GasRpcAbilitiesTags::Ability_Movement_TurnToLocation);
	ASC->CancelAbilities(&CancelTags);
	
	// 3. 给子类处理自己的死亡收尾
	// 敌人：停止行为树、通知等待中的 BTTask失败、清理AI委托
	// 玩家：以后可以禁用输入、进入死亡 UI 等
	OnDeathStarted_Server();
	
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
	FGameplayTagContainer TagContainer(GasRpcTags::GasRpcStateTags::State_Combat_HitReact);
	GetAbilitySystemComponent()->TryActivateAbilitiesByTag(TagContainer,true);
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



