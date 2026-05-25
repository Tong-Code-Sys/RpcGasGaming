#include"GasRpcTags.h"
namespace GasRpcTags
{
	namespace GasRpcAttributesTags
	{
		// === 初始化属性 ===
		UE_DEFINE_GAMEPLAY_TAG(Data_Init_HealthCurrent, "Data.Init.HealthCurrent");
		UE_DEFINE_GAMEPLAY_TAG(Data_Init_HealthMax, "Data.Init.HealthMax");
		UE_DEFINE_GAMEPLAY_TAG(Data_Init_HealthRegen, "Data.Init.HealthRegen");
		UE_DEFINE_GAMEPLAY_TAG(Data_Init_ManaCurrent, "Data.Init.ManaCurrent");
		UE_DEFINE_GAMEPLAY_TAG(Data_Init_ManaMax, "Data.Init.ManaMax");
		UE_DEFINE_GAMEPLAY_TAG(Data_Init_ManaRegen, "Data.Init.ManaRegen");
		UE_DEFINE_GAMEPLAY_TAG(Data_Init_FuryCurrent, "Data.Init.FuryCurrent");
		UE_DEFINE_GAMEPLAY_TAG(Data_Init_FuryMax, "Data.Init.FuryMax");
		UE_DEFINE_GAMEPLAY_TAG(Data_Init_FuryDecay, "Data.Init.FuryDecay");
		UE_DEFINE_GAMEPLAY_TAG(Data_Init_StaminaCurrent, "Data.Init.StaminaCurrent");
		UE_DEFINE_GAMEPLAY_TAG(Data_Init_StaminaMax, "Data.Init.StaminaMax");
		UE_DEFINE_GAMEPLAY_TAG(Data_Init_StaminaRegen, "Data.Init.StaminaRegen");
		UE_DEFINE_GAMEPLAY_TAG(Data_Init_Strength, "Data.Init.Strength");
		UE_DEFINE_GAMEPLAY_TAG(Data_Init_Agility, "Data.Init.Agility");
		UE_DEFINE_GAMEPLAY_TAG(Data_Init_Intelligence, "Data.Init.Intelligence");
		UE_DEFINE_GAMEPLAY_TAG(Data_Init_Armor, "Data.Init.Armor");
		UE_DEFINE_GAMEPLAY_TAG(Data_Init_MagicResist, "Data.Init.MagicResist");
		UE_DEFINE_GAMEPLAY_TAG(Data_Init_CreatureLevel, "Data.Init.CreatureLevel");
	}
	namespace GasRpcAbilityCostTags
	{
		UE_DEFINE_GAMEPLAY_TAG(Data_Cost_Dodge, "Data.Cost.Dodge");
	}
	namespace GasRpcAbilitiesTags
	{
		UE_DEFINE_GAMEPLAY_TAG(Ability_Action_Dodge, "Ability.Action.Dodge");
	}
	namespace GasRpcCooldown
	{
		UE_DEFINE_GAMEPLAY_TAG(Cooldown_Action_Dodge, "Cooldown.Action.Dodge");
	}
	namespace GasRpcEffectTags
	{
		UE_DEFINE_GAMEPLAY_TAG(Effect_CooldownReduction_Dodge, "Effect.CooldownReduction.Dodge");
	}
	namespace GasRpcStateTags
	{
		UE_DEFINE_GAMEPLAY_TAG(Data_Init_MagicResist, "State.Invincible");
		UE_DEFINE_GAMEPLAY_TAG(Data_Init_CreatureLevel, "State.Invincible.Dodge");
	}
	
	
	
	
	
	
	
	
	
	
	namespace Events
	{
		namespace Enemy
		{
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Enemy_HitReact,"Event.Enemy.HitReact","敌人命中反应事件")
		}
	}
}