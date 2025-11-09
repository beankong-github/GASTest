// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "SBAIController.generated.h"

/**
 * 
 */
UCLASS()
class GASTEST_API ASBAIController : public AAIController
{
	GENERATED_BODY()

public:
	ASBAIController();

public:
	UPROPERTY(VisibleAnywhere)
	class ASBPlayerCharacter* ChaseTargetPlayer = nullptr;

	UPROPERTY(VisibleAnywhere)
	FVector InitialPosition;

protected:
	UFUNCTION()
	void PerceptionInfoUpdated(const struct FActorPerceptionUpdateInfo& UpdateInfo);
protected:
	UPROPERTY(VisibleAnywhere)
	class UStateTreeAIComponent* StateTreeAI = nullptr;
	UPROPERTY(VisibleAnywhere)
	class UAIPerceptionComponent* AIPerception = nullptr;
	UPROPERTY(VisibleAnywhere)
	class UAISenseConfig_Sight* SightConfig = nullptr;
	UPROPERTY(VisibleAnywhere)
	class ASBPlayerController* ChaseTargetPlayerController = nullptr;


};
