// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "SBGA_PickupItem.generated.h"

/**
 * 
 */
UCLASS()
class GASTEST_API USBGA_PickupItem : public UGameplayAbility
{
	GENERATED_BODY()

	USBGA_PickupItem(const FObjectInitializer& ObjectInitializer);

	virtual void ActivateAbility(const struct FGameplayAbilitySpecHandle Handle, const struct FGameplayAbilityActorInfo* ActorInfo, const struct FGameplayAbilityActivationInfo ActivationInfo, const struct FGameplayEventData* TriggerEventData) override;

};
