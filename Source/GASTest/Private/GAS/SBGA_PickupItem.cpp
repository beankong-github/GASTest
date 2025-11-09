// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/SBGA_PickupItem.h"
#include "Game/SBGameplayTags.h"
#include "Character/SBCharacter.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"

USBGA_PickupItem::USBGA_PickupItem(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	ReplicationPolicy = EGameplayAbilityReplicationPolicy::ReplicateYes;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerInitiated;

	FAbilityTriggerData Trigger;
	Trigger.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	Trigger.TriggerTag = SBGameplayTag::Event_Interaction_PickupItem;
	AbilityTriggers.Add(Trigger);

}

void USBGA_PickupItem::ActivateAbility(const struct FGameplayAbilitySpecHandle Handle, const struct FGameplayAbilityActorInfo* ActorInfo, const struct FGameplayAbilityActivationInfo ActivationInfo, const struct FGameplayEventData* TriggerEventData)
{

	if (!ActorInfo || !ActorInfo->IsNetAuthority() || !TriggerEventData /*|| !GrantTagEffectClass*/)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, false, true);
		return;
	}


	ASBCharacter* Interactor = Cast<ASBCharacter>(ActorInfo->OwnerActor);
	if (IsValid(Interactor) == false || Interactor != ActorInfo->OwnerActor)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, false, true);
		return;
	}
	
	UAbilitySystemComponent* ASC = Interactor->GetAbilitySystemComponent();
	if (!ASC)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, false, true);
		return;
	}

	ASC->AddLooseGameplayTags(TriggerEventData->TargetTags);

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}
