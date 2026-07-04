#pragma once


#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

namespace GasRpcTags
{
	namespace GasRpcSetByCallerTags
	{
		// ================================
		// Attribute - Health
		// ================================
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Attribute_Health_Current);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Attribute_Health_Max);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Attribute_Health_Regen);
		// ================================
		// Attribute - Mana
		// ================================
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Attribute_Mana_Current);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Attribute_Mana_Max);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Attribute_Mana_Regen);
		// ================================
		// Attribute - Fury
		// ================================
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Attribute_Fury_Current);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Attribute_Fury_Max);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Attribute_Fury_Decay);
		// ================================
		// Attribute - Stamina
		// ================================
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Attribute_Stamina_Current);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Attribute_Stamina_Max);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Attribute_Stamina_Regen);
		// ================================
		// Attribute - Primary
		// ================================
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Attribute_Strength);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Attribute_Agility);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Attribute_Intelligence);
		// ================================
		// Attribute - Defense
		// ================================
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Attribute_Armor);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Attribute_MagicResist);
		// ================================
		// Attribute - Misc
		// ================================
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Attribute_CreatureLevel);
	}
	namespace GasRpcAbilitiesTags
	{
		// ================================// Movement // ================================
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Movement_Dodge);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Movement_TurnToLocation);
		// ================================// Combat // ================================
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Combat_LightAttack);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Combat_AI_Attack);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Combat_HitReact);
	}
	namespace GasRpcCooldownTags
	{
		// ================================// Movement// ================================
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cooldown_Movement_Dodge);
	}
	namespace GasRpcStateTags
	{
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Combat_Death);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Combat_ComboWindow);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Combat_Attacking);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Combat_HitReact);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Movement_Dodge);
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Movement_Turning);
	}
	namespace GasRpcInputTags
	{
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Input_Combat_LightAttack);
	}
}
