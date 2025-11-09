#pragma once

#include "NativeGameplayTags.h"

namespace SBGameplayTag
{
	// Actor State
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(ActorState_Hungry);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(ActorState_Closed);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(ActorState_Open);


	// Item
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Item);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Item_Key_Bronze);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Item_Key_Silver);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Item_Key_Gold);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Item_Food);

	// Gameplay Ability 
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GA_OpenDoor);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GA_PickupItem);

	// Gameplay Effect
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GE_UpdateHUD);

	// Event
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_AI_TargetFound); 
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_AI_TargetLost);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_PlayMontage);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Interaction_PickupItem);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Interaction_ConsumeItem);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Interaction_LostItem);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Interaction_OpenDoor);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Interaction_CloseDoor);
}