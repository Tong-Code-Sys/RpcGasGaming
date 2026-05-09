#pragma once


#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

namespace GasRpcTags
{
	namespace GasRpcAbilities
	{
		//Abilities
		//普通攻击连段，需要继续添加，没有连段用第一个
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ComboAttack_ComboWindow)
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ComboAttack_One)
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ComboAttack_Two)
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ComboAttack_Three)
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_ComboAttack_Four)

		//GameEvent
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Attack_CommonAttack) 
		
		//State
		//暂时无
		//Tags
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Tags_Abilities_ActivateOnGiven)
	}

	namespace Events
	{
		namespace Enemy
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Enemy_HitReact)
		}
	}
}
