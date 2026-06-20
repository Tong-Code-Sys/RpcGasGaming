// Fill out your copyright notice in the Description page of Project Settings.


#include "RpcGasAbilityComponent.h"

#include "RpcGasGaming/GasFramework/GamePlayTags/GasRpcTags.h"
#include "RpcGasGaming/RpcGasLibrary/RpcGasFormulaLibrary.h"


// Sets default values for this component's properties
URpcGasAbilityComponent::URpcGasAbilityComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void URpcGasAbilityComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void URpcGasAbilityComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                            FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void URpcGasAbilityComponent::HandleAutoActiveAbility(const FGameplayAbilitySpec& AbilitySpec)
{
	if (!IsValid(AbilitySpec.Ability))return;
	/*for (const FGameplayTag& Tags:AbilitySpec.Ability->GetAssetTags())
	{
		if (Tags.MatchesTagExact(GasRpcTags::GasRpcAbilities::Tags_Abilities_ActivateOnGiven))
		{
			TryActivateAbility(AbilitySpec.Handle);
			return;
		}
	}*/
}

void URpcGasAbilityComponent::OnGiveAbility(FGameplayAbilitySpec& AbilitySpec)
{
	Super::OnGiveAbility(AbilitySpec);
	
	HandleAutoActiveAbility(AbilitySpec);
}

void URpcGasAbilityComponent::OnRep_ActivateAbilities()
{
	Super::OnRep_ActivateAbilities();
	FScopedAbilityListLock ActiveScopeLock(*this);
	for (auto& AbilitySpec : GetActivatableAbilities())
	{
		HandleAutoActiveAbility(AbilitySpec);
	}
}

FGameplayEffectContextHandle URpcGasAbilityComponent::MakeEffectContext() const
{
	FGameplayEffectContextHandle BaseHandle = Super::MakeEffectContext();
	FGameplayEffectContext* BaseCtx = BaseHandle.Get();

	FRpcGasGameplayEffectContext* NewCtx = new FRpcGasGameplayEffectContext();

	if (BaseCtx)
	{
		AActor* Instigator = BaseCtx->GetInstigator();
		AActor* EffectCauser = BaseCtx->GetEffectCauser();

		if (Instigator || EffectCauser)
		{
			NewCtx->AddInstigator(Instigator, EffectCauser);
		}

		if (const UObject* SourceObject = BaseCtx->GetSourceObject())
		{
			NewCtx->AddSourceObject(SourceObject);
		}

		if (const FHitResult* Hit = BaseCtx->GetHitResult())
		{
			NewCtx->AddHitResult(*Hit, false);
		}

		const TArray<TWeakObjectPtr<AActor>>& Actors = BaseCtx->GetActors();
		if (Actors.Num() > 0)
		{
			NewCtx->AddActors(Actors, false);
		}

		if (BaseCtx->HasOrigin())
		{
			NewCtx->AddOrigin(BaseCtx->GetOrigin());
		}
	}

	return FGameplayEffectContextHandle(NewCtx);
}



