// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RpcGasGaming/Creature/CreatureBase.h"
#include "EnemyCampActor.generated.h"

UCLASS()
class RPCGASGAMING_API AEnemyCampActor : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AEnemyCampActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void SpawnEnemies();
	
private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USceneComponent> SceneRoot;

	// 篝火 / 房子 / 营地模型
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UStaticMeshComponent> CampMesh;

	// 默认敌人类型
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy Camp", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<ACreatureBase> DefaultEnemyClass;

	// 运行时记录生成出来的敌人
	UPROPERTY()
	TArray<TObjectPtr<ACreatureBase>> SpawnedEnemies;
};
