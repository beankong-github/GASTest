// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/SBGA_OpenDoor.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "AbilitySystemComponent.h"

USBGA_OpenDoor::USBGA_OpenDoor(const FObjectInitializer& ObjectInitializer)
    :Super(ObjectInitializer)
{
    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
    ReplicationPolicy = EGameplayAbilityReplicationPolicy::ReplicateYes;
    NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerInitiated;
}

bool USBGA_OpenDoor::ShouldAbilityRespondToEvent(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayEventData* Payload) const
{
    //if (!ActorInfo)
    //    return false;

    //if (Payload && Payload->Target)
    //{
    //    const AInteractableActor_Door* Door = Cast<AInteractableActor_Door>(Payload->Target);
    //    if (!Door) 
    //        return false;
    //    if (!Door->IsLocked()) 
    //        return false; // 이미 열려 있다.

    //    // 플레이어 ASC가 키 태그 보유했는지 확인
    //    if (ActorInfo->AbilitySystemComponent.IsValid())
    //    {
    //        FGameplayTagContainer Tags;
    //        ActorInfo->AbilitySystemComponent->GetOwnedGameplayTags(Tags);
    //        if (!Tags.HasTag(Door->GetRequireKeyTag()))
    //            return false;
    //    }
    //    return true;
    //}
    //return false;

    return false;
}

void USBGA_OpenDoor::ActivateAbility(const FGameplayAbilitySpecHandle Handle
	, const FGameplayAbilityActorInfo* ActorInfo
	, const FGameplayAbilityActivationInfo ActivationInfo
	, const FGameplayEventData* TriggerEventData)
{
    //if (!HasAuthority(&ActivationInfo))
    //{
    //    EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
    //    return;
    //}

    //AInteractableActor_Door* Door = nullptr;
    //if (TriggerEventData && TriggerEventData->Target)
    //    Door = const_cast<AInteractableActor_Door*>(Cast<AInteractableActor_Door>(TriggerEventData->Target));

    //if (Door)
    //{
    //    Door->OpenDoor();

    //    // 키 소비
    //    UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get();
    //    if (ASC)
    //    {
    //        ASC->RemoveActiveEffectsWithGrantedTags(FGameplayTagContainer(Door->GetRequireKeyTag()));
    //    }
    // }

    //EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}
