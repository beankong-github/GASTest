#include "Game/SBGameplayTags.h"

namespace SBGameplayTag
{
	// Item
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Item, "Item", "Item 최상위 태그");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Item_Key_Bronze, "Item.Key.Bronze", "문과 상호작용 할 수 있는 아이템. 등급 Bronze");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Item_Key_Silver, "Item.Key.Silver", "문과 상호작용 할 수 있는 아이템. 등급 Silver");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Item_Key_Gold, "Item.Key.Gold", "문과 상호작용 할 수 있는 아이템. 등급 Gold");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Item_Food, "Item.Food", "캐릭터 및 NPC의 배고픔 상태를 해소하는 아이템");

	// Gameplay Ability 
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GA_PickupItem, "GA.PickupItem", "아이템 줍기");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GA_OpenDoor, "GA.OpenDoor", "문열기");

	// Gameplay Effect
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GE_UpdateHUD, "GE.UpdateHUD", "HUD에 정보를 업데이트합니다.");

	// AI (state tree)
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_AI_TargetFound, "Event.AI.TargetFound", "State Tree Event - 타겟 발견 시 호출 이벤트");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_AI_TargetLost, "Event.AI.TargetLost", "State Tree Event - 타겟 놓침 시 호출 이벤트");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_PlayMontage, "Event.PlayMontage", "몽타주 플레이 이벤트");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Interaction_PickupItem, "Event.Interaction.PickupItem", "아이템 획득 인터렉션");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Interaction_ConsumeItem, "Event.Interaction.ConsumeItem", "아이템 소비 인터렉션, 효과 발동");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Interaction_LostItem, "Event.Interaction.LostItem", "아이템 잃기 인터렉션, 효과 X");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Interaction_OpenDoor, "Event.Interaction.OpenDoor", "문 열기 인터렉션");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Interaction_CloseDoor, "Event.Interaction.CloseDoor", "문 닫기 인터렉션");

}
