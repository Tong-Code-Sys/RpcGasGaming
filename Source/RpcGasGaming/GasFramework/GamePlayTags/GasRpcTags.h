#pragma once


#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

namespace GasRpcTags
{
	namespace GasRpcAttributesTags
	{
		// === 初始化属性 ===
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Init_HealthCurrent);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Init_HealthMax);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Init_HealthRegen);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Init_ManaCurrent);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Init_ManaMax);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Init_ManaRegen);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Init_FuryCurrent);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Init_FuryMax);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Init_FuryDecay);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Init_StaminaCurrent);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Init_StaminaMax);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Init_StaminaRegen);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Init_Strength);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Init_Agility);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Init_Intelligence);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Init_Armor);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Init_MagicResist);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Init_CreatureLevel);
	}
	namespace GasRpcAbilityCostTags
	{
		//闪避消耗数据标签
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Cost_Dodge);
		
	}
	namespace GasRpcAbilitiesTags
	{
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Action_Dodge);
	}
	namespace GasRpcCooldown
	{
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cooldown_Action_Dodge);
	}
	namespace GasRpcEffectTags
	{
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Effect_CooldownReduction_Dodge);
	}
	namespace GasRpcStateTags
	{
		//无敌
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Invincible);       
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Invincible_Dodge);
	}
	
	
	
	
	
	
	
	
	
	
	
	

	namespace Events
	{
		namespace Enemy
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Enemy_HitReact);
		}
	}
}
