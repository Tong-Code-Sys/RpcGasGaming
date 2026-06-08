// Fill out your copyright notice in the Description page of Project Settings.


#include "ComboComponent.h"

#include "RpcGasGaming/Creature/CreatureBase.h"
#include "RpcGasGaming/GasFramework/AbilitySystemComponent/RpcGasAbilityComponent.h"
#include "RpcGasGaming/GasFramework/GamePlayTags/GasRpcTags.h"



UComboComponent::UComboComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UComboComponent::BeginPlay()
{
	Super::BeginPlay();
	HandleAscInitialize();
}

void UComboComponent::NotifyComboWindowBegin()
{
	if (!OwnerAbilitySystemComponent) return;
	OwnerAbilitySystemComponent->AddLooseGameplayTag(GasRpcTags::GasRpcStateTags::State_Combat_ComboWindow);
}


void UComboComponent::NotifyComboWindowEnd()
{
	if (!OwnerAbilitySystemComponent) return;
	bool bHasInput = OwnerAbilitySystemComponent->HasMatchingGameplayTag(GasRpcTags::GasRpcInputTags::Input_Combat_LightAttack);
	OwnerAbilitySystemComponent->RemoveLooseGameplayTag(GasRpcTags::GasRpcStateTags::State_Combat_ComboWindow);
	if (!bHasInput)
	{
		ResetCombo();
		return;
	}
	OwnerAbilitySystemComponent->RemoveLooseGameplayTag(GasRpcTags::GasRpcInputTags::Input_Combat_LightAttack);
	const int32 NextComboIndex = CurrentComboIndex + 1;
	if (ComboAbilities.IsValidIndex(NextComboIndex))
	{
		CurrentComboIndex = NextComboIndex;
		const bool bActivated = OwnerAbilitySystemComponent->TryActivateAbilityByClass(ComboAbilities[CurrentComboIndex]);
		if (!bActivated)
		{
			ResetCombo();// 激活失败，清理所有标签和索引
		}
	}
	else
	{
		ResetCombo();
	}
}

void UComboComponent::InputComboAttack()
{
	if (!OwnerAbilitySystemComponent || ComboAbilities.Num() == 0)return;
	// 如果没有攻击，直接释放第一段技能
	if (!bIsCombo)
	{
		if (CreatureOwner && CreatureOwner->GetMesh())
		{
			UAnimInstance* AnimInstance = CreatureOwner->GetMesh()->GetAnimInstance();
			if (AnimInstance && AnimInstance->IsAnyMontagePlaying())
			{
				return;
			}
		}
		CurrentComboIndex=0;
		bIsCombo=true;
		OwnerAbilitySystemComponent->TryActivateAbilityByClass(ComboAbilities[0]);
		return;
	}
	// 已在攻击中，记录玩家想要连段
	if (OwnerAbilitySystemComponent->HasMatchingGameplayTag(GasRpcTags::GasRpcStateTags::State_Combat_ComboWindow))
	{
		if (!OwnerAbilitySystemComponent->HasMatchingGameplayTag(GasRpcTags::GasRpcInputTags::Input_Combat_LightAttack))
		{
			OwnerAbilitySystemComponent->AddLooseGameplayTag(GasRpcTags::GasRpcInputTags::Input_Combat_LightAttack);
		}
	}
}


void UComboComponent::HandleAscInitialize()
{
	if (!GetOwner()) return;
	CreatureOwner = Cast<ACreatureBase>(GetOwner());
	if (!CreatureOwner) return;
	OwnerAbilitySystemComponent = Cast<URpcGasAbilityComponent>(CreatureOwner->GetAbilitySystemComponent());
	if (!OwnerAbilitySystemComponent)
	{
		CreatureOwner->OnAscInitialize.AddDynamic(this, &UComboComponent::OnOwnerAscInitialize);
		return;
	}
	GiveComboAbilities();
}

void UComboComponent::OnOwnerAscInitialize(UAbilitySystemComponent* ASC, UAttributeSet* AS)
{
	OwnerAbilitySystemComponent = Cast<URpcGasAbilityComponent>(ASC);
	GiveComboAbilities();
}

void UComboComponent::ResetCombo()
{
	if (!OwnerAbilitySystemComponent) return;
	if (OwnerAbilitySystemComponent->HasMatchingGameplayTag(GasRpcTags::GasRpcStateTags::State_Combat_ComboWindow))
	{
		OwnerAbilitySystemComponent->RemoveLooseGameplayTag(GasRpcTags::GasRpcStateTags::State_Combat_ComboWindow);
	}
	if (OwnerAbilitySystemComponent->HasMatchingGameplayTag(GasRpcTags::GasRpcInputTags::Input_Combat_LightAttack))
	{
		OwnerAbilitySystemComponent->RemoveLooseGameplayTag(GasRpcTags::GasRpcInputTags::Input_Combat_LightAttack);
	}
	bIsCombo=false;
	CurrentComboIndex = 0;
}

void UComboComponent::GiveComboAbilities()
{
	if (CreatureOwner->HasAuthority())
	{
		for(const auto& Ability:ComboAbilities)
		{
			FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(Ability);
			OwnerAbilitySystemComponent->GiveAbility(AbilitySpec);
		}
	}
}











