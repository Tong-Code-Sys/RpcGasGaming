// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ArrowComponent.h"
#include "RpcGasGaming/Creature/CreatureBase.h"
#include "EnemyCampSpawnPointComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RPCGASGAMING_API UEnemyCampSpawnPointComponent : public UArrowComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UEnemyCampSpawnPointComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// 是否启用这个出生点
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy Camp")
	bool bEnabled = true;

	// 这个点单独生成什么敌人。
	// 如果为空，就使用 EnemyCampActor 的默认敌人类型。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy Camp")
	TSubclassOf<ACreatureBase> EnemyClassOverride;
};
