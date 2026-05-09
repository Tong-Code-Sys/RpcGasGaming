#include"GasRpcTags.h"
namespace GasRpcTags
{
	namespace GasRpcAbilities
	{
		//Abilities
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ComboAttack_ComboWindow,"Ability.ComboAttack.ComboWindow","可连段攻击的窗口开启")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ComboAttack_One,"Ability.ComboAttack.One","普通攻击第一段")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ComboAttack_Two,"Ability.ComboAttack.Two","普通攻击第二段")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ComboAttack_Three,"Ability.ComboAttack.Three","普通攻击第三段")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ComboAttack_Four,"Ability.ComboAttack.Four","普通攻击第四段")
		//State
		//暂时无
		//GameEvent事件
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Attack_CommonAttack,"Event.Attack.CommonAttack","GameEvent事件普通攻击")
		//Tags
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Tags_Abilities_ActivateOnGiven,"Tags.Abilities.ActivateOnGiven","授予后应该立刻激活")
	}
	namespace Events
	{
		namespace Enemy
		{
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Enemy_HitReact,"Event.Enemy.HitReact","敌人命中反应事件")
		}
	}
}