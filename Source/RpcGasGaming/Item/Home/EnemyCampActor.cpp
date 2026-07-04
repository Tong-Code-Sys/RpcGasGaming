// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyCampActor.h"

#include "EnemyCampSpawnPointComponent.h"
#include "Components/ArrowComponent.h"
#include "Kismet/GameplayStatics.h"
#include "RpcGasGaming/Creature/AICharacter/AICharacterBase.h"
// Sets default values
AEnemyCampActor::AEnemyCampActor()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	CampMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CampMesh"));
	CampMesh->SetupAttachment(SceneRoot);

	CampMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

// Called when the game starts or when spawned
void AEnemyCampActor::BeginPlay()
{
	Super::BeginPlay();
	// 联网游戏：只在服务器生成敌人
	if (!HasAuthority())
	{
		return;
	}
	SpawnEnemies();
}

void AEnemyCampActor::SpawnEnemies()
{
	UWorld* WorldContext = GetWorld();
	if (!WorldContext) return;
	
	TArray<UEnemyCampSpawnPointComponent*> SpawnPoints;
	GetComponents<UEnemyCampSpawnPointComponent>(SpawnPoints);
	for (UEnemyCampSpawnPointComponent* SpawnPoint : SpawnPoints)
	{
		if (!SpawnPoint || !SpawnPoint->bEnabled) continue;
		TSubclassOf<ACreatureBase> EnemyClass = SpawnPoint->EnemyClassOverride;
		if (!EnemyClass) EnemyClass = DefaultEnemyClass;
		if (!EnemyClass) continue;
		
		const FTransform SpawnTransform = SpawnPoint->GetComponentTransform();
		
		AAICharacterBase* Enemy = WorldContext->SpawnActorDeferred<AAICharacterBase>(
	        EnemyClass,
	        SpawnTransform,
	        this,
	        nullptr,
	        ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn
        );

		if (!Enemy) continue;
		
		// 第一版：返回点 = 出生点，巡逻中心 = 出生点
		Enemy->SetHomeInfo(
			this,
			SpawnTransform,
			SpawnTransform.GetLocation()
		);

		UGameplayStatics::FinishSpawningActor(Enemy, SpawnTransform);

		SpawnedEnemies.Add(Enemy);
	}
}
	

