// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "SBGA_OpenDoor.generated.h"

/**
 * 
 */
UCLASS()
class GASTEST_API USBGA_OpenDoor : public UGameplayAbility
{
	GENERATED_BODY()
	
public:
	USBGA_OpenDoor(const FObjectInitializer& ObjectInitializer);
	virtual bool ShouldAbilityRespondToEvent(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayEventData* Payload) const override;
	
	/** Actually activate ability, do not call this directly */
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

};
