// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "MotionWarpingComponent.h"
#include "GameFramework/Character.h"
#include "RpcGasGaming/GasCore/Information/CombatInformation.h"
#include "RpcGasGaming/GasFramework/Components/ArmamentComponent.h"
#include "CreatureBase.generated.h"

class UEnemyAIConfig;
class UBehaviorTree;
enum class ECalculateDirection : uint8;
class UArmamentComponent;
class UComboComponent;
struct FGameplayEffectSpecHandle;
struct FGameplayTag;
class UAttributeSet;
class UGameplayEffect;
class URpcGasAttributeSet;
class AWeaponBase;
class UGameplayAbility;

//广播ASC和AS已经初始化完毕
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FAscAsInitialize,UAbilitySystemComponent*,ASC,UAttributeSet*,AS);
//通知UI单位已经死亡
DECLARE_MULTICAST_DELEGATE(FOnDeathForUISignature);
// 转身完成回调。
// 参数 bSucceeded 表示转身是否成功完成。
// true：正常完成
// false：被打断、取消、失败
DECLARE_MULTICAST_DELEGATE_OneParam(FTurnToLocationFinishedSignature, bool bSucceeded);
// AI攻击完成回调。
DECLARE_MULTICAST_DELEGATE_OneParam(FAIAttackFinishedSignature, bool bSucceeded);

USTRUCT(BlueprintType)
struct FEnemyHomeInfo
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<AActor> HomeActor = nullptr;

	// 敌人脱战后回到的位置和朝向
	UPROPERTY()
	FTransform ReturnTransform = FTransform::Identity;

	// 巡逻中心，可以是出生点，也可以是篝火/营地中心
	UPROPERTY()
	FVector PatrolCenterLocation = FVector::ZeroVector;

	UPROPERTY()
	bool bHasHomeInfo = false;
};

UCLASS()
class RPCGASGAMING_API ACreatureBase : public ACharacter,public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ACreatureBase();
	virtual UAttributeSet* GetAttributeSet() const {return nullptr;}
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	//广播ASC和AS已经初始化完毕
	UPROPERTY(BlueprintAssignable)
	FAscAsInitialize OnAscInitialize;
	//广播自己的UI单位死亡
	FOnDeathForUISignature OnDeathForUI;

protected:
	virtual void BeginPlay() override;
	virtual void LeftClick(){};//左键攻击等拓展功能
	virtual void RightClick(){};//右键移动等拓展功能
	virtual void CreatureDodge(){};//闪避

public:
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	FName GetCreatureName() const {return CreatureName;}
	ECalculateDirection GetLastHitDirection() const{return LastHitDirection;}
	
protected:
	//*************GAS 核心:*************//
	// 属性集
	UPROPERTY()
	TObjectPtr<URpcGasAttributeSet> AttributeSet = nullptr;
	// 默认拥有的GE，属性的初始化，血量蓝量体力条等恢复
	UPROPERTY(EditDefaultsOnly, Category = "GAS|Attributes")
	TArray<TSubclassOf<UGameplayEffect>> DefaultPassiveEffects;
	// 初始化获取的技能
	UPROPERTY(EditDefaultsOnly, Category = "GAS|Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartUpCreatureAbilities;
	
	//*************初始化流程：*************//
	// 赋予初始技能
	virtual void GiveStartUpAbilities();
	// 应用默认被动效果（回血、回体力、回蓝等）
	void ApplyDefaultPassiveEffects();
	// 子类重写，注入差异化初始属性数值
	virtual void ApplyAttributeDefaults(FGameplayEffectSpecHandle& SpecHandle) {}
	// 初始化数据表格(根据表格数据初始化属性)
	UPROPERTY(EditAnywhere, Category = "GAS|DataTable")
	UDataTable* CreatureDataTable;
	//单位名称
	UPROPERTY(EditAnywhere, Category = "GAS|CreatureName")
	FName CreatureName;
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	//受击方向
	UPROPERTY()
	ECalculateDirection LastHitDirection = ECalculateDirection::Forward;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UGameplayEffect>DeathStateEffect;
	virtual void HandleDeath(float Damage,ECalculateDirection HitDirection,AActor* InstigatorActor);
	virtual void HandleDamageTaken(float Damage,ECalculateDirection HitDirection,AActor* InstigatorActor);
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_StartDeathRagdoll(FVector_NetQuantizeNormal ImpulseDirection,float ImpulseStrength);
	
	
	// 动作扭曲组件:
	UPROPERTY(BlueprintReadOnly, Category = "GAS|MotionWarping")
	UMotionWarpingComponent* MotionWarpingComponent;
	// 攻击连招组件
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="GAS|Component")
	TObjectPtr<UComboComponent> CreatureComboComponent;
	// 战斗组件
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="GAS|Component")
	TObjectPtr<UArmamentComponent> ArmamentComponent;

public:
	AWeaponBase* GetCreatureWeapon() const {return ArmamentComponent->GetEquippedWeapon();}
	UMotionWarpingComponent* GetMotionWarpingComponent() const {return MotionWarpingComponent;}
	UComboComponent* GetCreatureComboComponent() const {return CreatureComboComponent;}
	UArmamentComponent* GetCreatureCombatReactionComponent() const {return ArmamentComponent;}
	UBehaviorTree* GetBehaviorTree() const {return AIBehaviorTree;}
	UEnemyAIConfig* GetAIConfig() const {return EnemyAIConfig;}
	
    //AI相关
protected:
	UPROPERTY(EditAnywhere)
	TObjectPtr<UBehaviorTree> AIBehaviorTree;
	// 选择一个派生自 UEnemyAIConfig 的 Blueprint 类
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "AI")
	TObjectPtr<UEnemyAIConfig> EnemyAIConfig;
	//出身点的信息
	UPROPERTY()
	FEnemyHomeInfo HomeInfo;
	
public:
	void SetHomeInfo(
		AActor* InHomeActor,
		const FTransform& InReturnTransform,
		const FVector& InPatrolCenterLocation
	);
	//起始点相关
	AActor* GetHomeActor() const;
	FVector GetReturnLocation() const;
	FRotator GetReturnRotation() const;
	FTransform GetReturnTransform() const;
	FVector GetPatrolCenterLocation() const;

	// 行为树请求角色转向某个世界坐标。
	// 这里后面会负责保存PendingTurnTargetLocation，并施放GA_Movement_TurnToLocation。
	bool RequestTurnToLocation(const FVector& TargetLocation);

	// 行为树被中断时调用，用来取消当前转身Ability。
	void CancelTurnToLocation();

	// 转身 Ability 结束时调用，用来通知正在等待的BTTask。
	void NotifyTurnToLocationFinished(bool bSucceeded);
	
	/* 转身 Ability 激活后，用这个函数读取行为树传进来的目标点。*/
	bool GetPendingTurnTargetLocation(FVector& OutTargetLocation) const;
	
	/* 转身完成 / 失败 / 取消后清理目标点。*/
	void ClearPendingTurnTargetLocation();
	
	// BTTask 会监听这个委托，等待转身 Ability 结束。
	FTurnToLocationFinishedSignature OnTurnToLocationFinished;
	
	
	/* AI攻击目标 */
	bool RequestAIAttack(const AActor* TargetActor) const;
	
	// 攻击 Ability 结束时调用，用来通知正在等待的BTTask。
	void NotifyAttackFinished(bool bSucceeded);
	
	// BTTask 会监听这个委托，等待攻击 Ability 结束。
	FAIAttackFinishedSignature OnAIAttackFinished;
	
protected:

	// 行为树传给转身 Ability 的目标点。
	// 例如 PatrolLocation、LastKnownTargetLocation 等。
	UPROPERTY()
	FVector PendingTurnTargetLocation = FVector::ZeroVector;

	// 不要用 FVector 是否为 Zero 判断目标是否有效。因为世界原点 (0,0,0) 也可能是合法目标点。
	UPROPERTY()
	bool bHasPendingTurnTargetLocation = false;
	
public:
	
	/*同步 MotionWarping Target。服务器调用，所有端都会设置同一个 WarpTarget。这样 RootMotion Montage 在客户端也能按同样目标做 MotionWarping。*/
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_UpdateMotionWarpingTarget(
		FName WarpTargetName,
		const FTransform& WarpTargetTransform
	);

	/*清理 MotionWarping Target。转身结束、取消、被打断时调用。*/
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_RemoveMotionWarpingTarget(FName WarpTargetName);
};
