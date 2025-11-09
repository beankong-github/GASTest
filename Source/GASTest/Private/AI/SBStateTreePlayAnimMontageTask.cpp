#pragma once

#include "AI/SBStateTreePlayAnimMontageTask.h"
#include "StateTreeExecutionContext.h"
#include "AbilitySystemInterface.h"
#include "Animation/AnimMontage.h"
#include "Game/SBGameplayTags.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GAS/SBGA_PlayAnimMontage.h"

EStateTreeRunStatus FStateTreePlayAnimMontageTask::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData<FInstanceDataType>(*this);

	return InstanceData.OnEnterState(Context, *this);
}

void FStateTreePlayAnimMontageTask::ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData<FInstanceDataType>(*this);

	InstanceData.OnExitState(Context, Transition.CurrentRunStatus);
}

EStateTreeRunStatus FStateTreePlayAnimMontageTask::Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData<FInstanceDataType>(*this);

	if (InstanceData.GetPendingTaskStatus() != EStateTreeRunStatus::Unset)
	{
		return InstanceData.GetPendingTaskStatus();
	}

	return EStateTreeRunStatus::Running;
}

EStateTreeRunStatus FStateTreePlayAnimMontageData::OnEnterState(const FStateTreeExecutionContext& Context, const FStateTreePlayAnimMontageTask& TaskNode)
{
	return TryPlayAnimation(Context.GetInstanceDataStructRef(TaskNode));
}

void FStateTreePlayAnimMontageData::OnExitState(const FStateTreeExecutionContext& Context, EStateTreeRunStatus RunStatus)
{
	if (AbilitySpecHandle.IsValid())
	{
		if (IAbilitySystemInterface* AbilitySystemInterface = Cast<IAbilitySystemInterface>(CharacterActor))
		{
			if (UAbilitySystemComponent* AbilityComponent = AbilitySystemInterface->GetAbilitySystemComponent())
			{
				if (FGameplayAbilitySpec* AbilitySpec = AbilityComponent->FindAbilitySpecFromHandle(AbilitySpecHandle))
				{
					UGameplayAbility* AbilityInstance = AbilitySpec->GetPrimaryInstance();
					if (AbilityInstance && GameplayAbilityDelegateHandle.IsValid())
					{
						AbilityInstance->OnGameplayAbilityEndedWithData.Remove(GameplayAbilityDelegateHandle);
						GameplayAbilityDelegateHandle.Reset();
					}

					//if (RunStatus == EStateTreeRunStatus::Failed || RunStatus == EStateTreeRunStatus::Stopped)
					{
						if (bCanceledByMontageInterruption == false)
						{
							// 몽타주가 인터럽트 되어 캔슬된 경우는 다른 몽타주가 재생 중일 확률이 있으므로 Cancel하지않음
							AbilityComponent->CancelAbility(AbilitySpec->Ability);
						}
					}
				}
			}
		}
		AbilitySpecHandle = FGameplayAbilitySpecHandle();
	}
}

EStateTreeRunStatus FStateTreePlayAnimMontageData::TryPlayAnimation(TStateTreeInstanceDataStructRef<FStateTreePlayAnimMontageData> InstanceDataRef)
{

	IAbilitySystemInterface* AbilitySystemInterface = Cast<IAbilitySystemInterface>(CharacterActor);
	if (AbilitySystemInterface == nullptr || AnimMontageToPlay.IsNull())
	{
		return EStateTreeRunStatus::Failed;
	}
	UAbilitySystemComponent* AbilityComponent = AbilitySystemInterface->GetAbilitySystemComponent();
	if (AbilityComponent == nullptr)
	{
		return EStateTreeRunStatus::Failed;
	}
	FGameplayAbilitySpec* AbilitySpec = AbilityComponent->FindAbilitySpecFromClass(PlayAnimAbility);
	if(AbilitySpec == nullptr)
	{
		return EStateTreeRunStatus::Failed;
	}
	USBGA_PlayAnimMontage* Ability = Cast<USBGA_PlayAnimMontage>(AbilitySpec->GetPrimaryInstance());
	if (Ability == nullptr)
	{
		return EStateTreeRunStatus::Failed;
	}

	AbilitySpecHandle = AbilitySpec->Handle;
	Ability->OnGameplayAbilityEndedWithData.Remove(GameplayAbilityDelegateHandle);


	FGameplayEventData GameplayEventData;
	GameplayEventData.EventTag = SBGameplayTag::Event_PlayMontage;
	GameplayEventData.Instigator = CharacterActor;
	
	// 1) TargetData 생성
	FGameplayAbilityTargetData_PlayAnimMontage* TD = new FGameplayAbilityTargetData_PlayAnimMontage();
	TD->AnimMontage = AnimMontageToPlay; 
	TD->PlayRate = PlayRate;
	TD->NumLoop = NumLoop;

	// 2) Handle에 소유권 넘기기
	FGameplayAbilityTargetDataHandle Handle;
	Handle.Add(TD);

	// 3) Data에 '값'으로 복사
	GameplayEventData.TargetData = Handle;


	if (AbilityComponent->HandleGameplayEvent(SBGameplayTag::Event_PlayMontage, &GameplayEventData))
	{
		GameplayAbilityDelegateHandle = AbilityComponent->OnAbilityEnded.AddLambda([InstanceDataRef](const FAbilityEndedData& AbilityEndData)
			
			{
				FStateTreePlayAnimMontageData* InstanceData = InstanceDataRef.GetPtr();
				if(ensure(InstanceData))
				{
					if (IsValid(AbilityEndData.AbilityThatEnded))
					{
						AbilityEndData.AbilityThatEnded->OnGameplayAbilityEndedWithData.Remove(InstanceData->GameplayAbilityDelegateHandle);
						InstanceData->GameplayAbilityDelegateHandle.Reset();
					}

					if (AbilityEndData.bWasCancelled)
					{
						InstanceData->bCanceledByMontageInterruption = true;
						InstanceData->PendingTaskStatus = EStateTreeRunStatus::Failed;
					}
					else
					{
						InstanceData->PendingTaskStatus = EStateTreeRunStatus::Succeeded;
					}
				}
			}
		);
		return EStateTreeRunStatus::Running;
	}

	return EStateTreeRunStatus::Failed;
}
