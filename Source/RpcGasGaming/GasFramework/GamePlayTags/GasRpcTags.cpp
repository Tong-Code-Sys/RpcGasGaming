#include"GasRpcTags.h"
namespace GasRpcTags
{
	namespace GasRpcSetByCallerTags
	{
		// ================================// Health// ================================
		UE_DEFINE_GAMEPLAY_TAG(SetByCaller_Attribute_Health_Current,"SetByCaller.Attribute.Health.Current");
		UE_DEFINE_GAMEPLAY_TAG(SetByCaller_Attribute_Health_Max,"SetByCaller.Attribute.Health.Max");
		UE_DEFINE_GAMEPLAY_TAG(SetByCaller_Attribute_Health_Regen,"SetByCaller.Attribute.Health.Regen");
		// ================================// Mana// ================================
		UE_DEFINE_GAMEPLAY_TAG(SetByCaller_Attribute_Mana_Current,"SetByCaller.Attribute.Mana.Current");
		UE_DEFINE_GAMEPLAY_TAG(SetByCaller_Attribute_Mana_Max,"SetByCaller.Attribute.Mana.Max");
		UE_DEFINE_GAMEPLAY_TAG(SetByCaller_Attribute_Mana_Regen,"SetByCaller.Attribute.Mana.Regen");
		// ================================// Fury// ================================
		UE_DEFINE_GAMEPLAY_TAG(SetByCaller_Attribute_Fury_Current,"SetByCaller.Attribute.Fury.Current");
		UE_DEFINE_GAMEPLAY_TAG(SetByCaller_Attribute_Fury_Max,"SetByCaller.Attribute.Fury.Max");
		UE_DEFINE_GAMEPLAY_TAG(SetByCaller_Attribute_Fury_Decay,"SetByCaller.Attribute.Fury.Decay");
		// ================================// Stamina// ================================
		UE_DEFINE_GAMEPLAY_TAG(SetByCaller_Attribute_Stamina_Current,"SetByCaller.Attribute.Stamina.Current");
		UE_DEFINE_GAMEPLAY_TAG(SetByCaller_Attribute_Stamina_Max,"SetByCaller.Attribute.Stamina.Max");
		UE_DEFINE_GAMEPLAY_TAG(SetByCaller_Attribute_Stamina_Regen,"SetByCaller.Attribute.Stamina.Regen");
		// ================================// Primary Attribute// ================================
		UE_DEFINE_GAMEPLAY_TAG(SetByCaller_Attribute_Strength,"SetByCaller.Attribute.Strength");
		UE_DEFINE_GAMEPLAY_TAG(SetByCaller_Attribute_Agility,"SetByCaller.Attribute.Agility");
		UE_DEFINE_GAMEPLAY_TAG(SetByCaller_Attribute_Intelligence,"SetByCaller.Attribute.Intelligence");
		// ================================// Defense Attribute// ================================
		UE_DEFINE_GAMEPLAY_TAG(SetByCaller_Attribute_Armor,"SetByCaller.Attribute.Armor");
		UE_DEFINE_GAMEPLAY_TAG(SetByCaller_Attribute_MagicResist,"SetByCaller.Attribute.MagicResist");
		// ================================// Misc// ================================
		UE_DEFINE_GAMEPLAY_TAG(SetByCaller_Attribute_CreatureLevel,"SetByCaller.Attribute.CreatureLevel");
	}
	
	namespace GasRpcAbilitiesTags
	{
		// ================================// Movement// ================================
		UE_DEFINE_GAMEPLAY_TAG(Ability_Movement_Dodge, "Ability.Movement.Dodge");
		UE_DEFINE_GAMEPLAY_TAG(Ability_Movement_TurnToLocation, "Ability.Movement.TurnToLocation");
		// ================================// Combat// ================================
		UE_DEFINE_GAMEPLAY_TAG(Ability_Combat_LightAttack, "Ability.Combat.LightAttack");
		UE_DEFINE_GAMEPLAY_TAG(Ability_Combat_AI_Attack, "Ability.Combat.AI.Attack");
		UE_DEFINE_GAMEPLAY_TAG(Ability_Combat_HitReact, "Ability.Combat.HitReact");
	}
	
	namespace GasRpcCooldownTags
	{
		// ================================// Movement// ================================
		UE_DEFINE_GAMEPLAY_TAG(Cooldown_Movement_Dodge, "Cooldown.Movement.Dodge");;
	}
	
	namespace GasRpcStateTags
	{
		UE_DEFINE_GAMEPLAY_TAG(State_Combat_Death, "State.Combat.Death");
		UE_DEFINE_GAMEPLAY_TAG(State_Combat_ComboWindow, "State.Combat.ComboWindow");
		UE_DEFINE_GAMEPLAY_TAG(State_Combat_Attacking, "State.Combat.Attacking");
		UE_DEFINE_GAMEPLAY_TAG(State_Combat_HitReact, "State.Combat.HitReact");
		UE_DEFINE_GAMEPLAY_TAG(State_Movement_Dodge, "State.Movement.Dodge");
		UE_DEFINE_GAMEPLAY_TAG(State_Movement_Turning, "State.Movement.Turning");
	}
	namespace GasRpcInputTags
	{
		UE_DEFINE_GAMEPLAY_TAG(Input_Combat_LightAttack, "Input.Combat.LightAttack");
	}
}