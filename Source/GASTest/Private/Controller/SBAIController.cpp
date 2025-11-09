// Fill out your copyright notice in the Description page of Project Settings.


#include "Controller/SBAIController.h"
#include "Components/StateTreeAIComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AIPerceptionComponent.h"
#include "Controller/SBPlayerController.h"
#include "Character/SBPlayerCharacter.h"
#include "GameFramework/Character.h"
#include "Game/SBGameplayTags.h"

ASBAIController::ASBAIController()
{
	StateTreeAI = CreateDefaultSubobject<UStateTreeAIComponent>(TEXT("StateTreeAI"));
	StateTreeAI->SetStartLogicAutomatically(true);

	AIPerception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerception"));
	SetPerceptionComponent(*AIPerception);

    // Sight Config
    SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
    SightConfig->SightRadius = 700.f;
    SightConfig->LoseSightRadius = 1000.f;
    SightConfig->PeripheralVisionAngleDegrees = 30.f;
    SightConfig->SetMaxAge(5.f);
    SightConfig->AutoSuccessRangeFromLastSeenLocation = -1.f;

    // Detect only specific actors 
    SightConfig->DetectionByAffiliation.bDetectEnemies = true;
    SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
    SightConfig->DetectionByAffiliation.bDetectFriendlies = true;

    AIPerception->ConfigureSense(*SightConfig);
    AIPerception->SetDominantSense(SightConfig->GetSenseImplementation());

	AIPerception->OnTargetPerceptionInfoUpdated.AddDynamic(this, &ASBAIController::PerceptionInfoUpdated);

}

void ASBAIController::PerceptionInfoUpdated(const struct FActorPerceptionUpdateInfo& UpdateInfo)
{
    static FAISenseID SightSenseID = SightConfig->GetSenseID();

    if (UpdateInfo.Stimulus.Type == SightSenseID)
    {
        if (ACharacter* TargetCharacter = Cast<ACharacter>(UpdateInfo.Target))
        {
            if (ASBPlayerController* TargetPlayerController = Cast<ASBPlayerController>(TargetCharacter->GetController()))
            {
                // 대상을 찾은 경우
                if (UpdateInfo.Stimulus.IsActive() && !UpdateInfo.Stimulus.IsExpired())
                {
                    if (!ChaseTargetPlayerController)
                    {
                        ChaseTargetPlayer = Cast<ASBPlayerCharacter>(TargetPlayerController->GetPawn());
                        if(ChaseTargetPlayer)
                        { 
                          ChaseTargetPlayerController = TargetPlayerController;
                      
                            // 이벤트 발송
                            StateTreeAI->SendStateTreeEvent(FStateTreeEvent(SBGameplayTag::Event_AI_TargetFound));
                        }
                    }
                }
                // 대상을 잃어버린 경우
                else
                {
                    if (ChaseTargetPlayerController
                        && ChaseTargetPlayerController == TargetPlayerController)
                    {
                        ChaseTargetPlayerController = nullptr;
                        ChaseTargetPlayer = nullptr;

                        // 이벤트 발송
                        StateTreeAI->SendStateTreeEvent(FStateTreeEvent(SBGameplayTag::Event_AI_TargetLost));
                    }
                }

            }
        }
    }
}