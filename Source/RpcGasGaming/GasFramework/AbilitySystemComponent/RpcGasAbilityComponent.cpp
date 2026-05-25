// Fill out your copyright notice in the Description page of Project Settings.


#include "RpcGasAbilityComponent.h"

#include "RpcGasGaming/GasFramework/GamePlayTags/GasRpcTags.h"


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

