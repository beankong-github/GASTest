// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayAbilitySpecHandle.h"
#include "SBProximityInteractableActor.generated.h"

UCLASS(Blueprintable)
class GASTEST_API ASBProximityInteractableActor : public AActor
{
	GENERATED_BODY()

public:
	ASBProximityInteractableActor();

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	virtual void OnBeginOverlap(class UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtehrComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	virtual void OnEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

protected:
	UPROPERTY(VisibleAnywhere)
	class USphereComponent* InteractionTriggerComponent;

	UPROPERTY(VisibleAnywhere)
	class UInteractionTargetComponent* InteractionTargetComponent;

	UPROPERTY(VisibleAnywhere)
	class UWidgetComponent* WidgetComponent;
};
