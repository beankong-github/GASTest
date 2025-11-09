// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/SBGA_PlayAnimMontage.h"
#include "Character/SBCharacter.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Game/SBGameplayTags.h"


USBGA_PlayAnimMontage::USBGA_PlayAnimMontage(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	ReplicationPolicy = EGameplayAbilityReplicationPolicy::ReplicateYes;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerInitiated;

	FAbilityTriggerData Trigger;
	Trigger.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	Trigger.TriggerTag = SBGameplayTag::Event_PlayMontage;
	AbilityTriggers.Add(Trigger);
}


void USBGA_PlayAnimMontage::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	if (TriggerEventData == nullptr || ActorInfo == nullptr)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, false, true);
		return;
	}
	
	if (CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		ASBCharacter* Occupant = Cast<ASBCharacter>(ActorInfo->OwnerActor);
		if (IsValid(Occupant) == false)
		{
			CancelAbility(Handle, ActorInfo, ActivationInfo, false);
			return;
		}

		if(!HandelEventData(TriggerEventData))
		{
			CancelAbility(Handle, ActorInfo, ActivationInfo, false);
			return;
		}
		if(PlayAnimMontage(AnimMontage,PlayRate, SectionName, TaskName, bStopWhenAbilityEnds) == false)
		{
			EndAbilityWithMontage();
			return;	
		}
	}
}

void USBGA_PlayAnimMontage::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	if (CurrentAnimTask)
	{
		ClearAnimTaskDelegates(CurrentAnimTask);
		CurrentAnimTask->EndTask();
		CurrentAnimTask = nullptr;
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}


bool USBGA_PlayAnimMontage::PlayAnimMontage(class UAnimMontage* InMontageToPlay, float InPlayRate /*= 1.0f*/, const FName& InSectionName /*= NAME_None*/, const FName& InTaskName /*= NAME_None*/, bool InbStopWhenAbilityEnds /*= true*/)
{
	if(!InMontageToPlay)
		return false;


	if (CurrentAnimTask)
	{
		ClearAnimTaskDelegates(CurrentAnimTask);
		CurrentAnimTask->EndTask();
		CurrentAnimTask = nullptr;
	}

	CurrentAnimTask = CreateAnimTask(InTaskName, InMontageToPlay, InPlayRate, InSectionName, InbStopWhenAbilityEnds);
	if(CurrentAnimTask == nullptr)
	{ 
		return false;
	}

	CurrentAnimTask->OnCancelled.AddDynamic(this, &ThisClass::CancelAbilityWithMontage);
	CurrentAnimTask->OnInterrupted.AddDynamic(this, &ThisClass::CancelAbilityWithMontage);
	CurrentAnimTask->OnBlendOut.AddDynamic(this, &ThisClass::OnEndMontage);
	CurrentAnimTask->OnCompleted.AddDynamic(this, &ThisClass::OnEndMontage);


	CurrentAnimTask->ReadyForActivation();
	return true;
}

class UAbilityTask_PlayMontageAndWait* USBGA_PlayAnimMontage::CreateAnimTask(FName TaskInstanceName, UAnimMontage* MontageToPlay, float InPlayRate /*= 1.f*/, FName InStartSection /*= NAME_None*/, bool InbStopWhenAbilityEnds /*= true*/, float InAnimRootMotionTranslationScale /*= 1.f*/, float InStartTimeSeconds /*= 0.f*/, bool InbAllowInterruptAfterBlendOut /*= false*/)
{
	return UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this,TaskInstanceName, MontageToPlay, InPlayRate, InStartSection, InbStopWhenAbilityEnds, InAnimRootMotionTranslationScale, InStartTimeSeconds, InbAllowInterruptAfterBlendOut);
}

bool USBGA_PlayAnimMontage::HandelEventData(const FGameplayEventData* TriggerEventData)
{
	for (const TSharedPtr<FGameplayAbilityTargetData>& TargetData : TriggerEventData->TargetData.Data)
	{
		const FGameplayAbilityTargetData_PlayAnimMontage* MontageData = static_cast<const FGameplayAbilityTargetData_PlayAnimMontage*>(TargetData.Get());
		if (MontageData != nullptr)
		{
			AnimMontage = MontageData->AnimMontage.LoadSynchronous();
			PlayRate = MontageData->PlayRate;
			SectionName = MontageData->SectionName;
			TaskName= MontageData->TaskName;
			bStopWhenAbilityEnds = MontageData->bStopWhenAbilityEnds;
			NumLoop = MontageData->NumLoop;
			return true;
		}
	}
	return false;
}

void USBGA_PlayAnimMontage::OnEndMontage()
{
	if(--NumLoop == 0)
	{
		EndAbilityWithMontage();
	}
	else
	{
		PlayAnimMontage(AnimMontage, PlayRate, SectionName, TaskName, bStopWhenAbilityEnds);
	}
}

void USBGA_PlayAnimMontage::EndAbilityWithMontage()
{

	EndAbility(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), GetCurrentActivationInfo(), true, false);
}

void USBGA_PlayAnimMontage::CancelAbilityWithMontage()
{
	EndAbility(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), GetCurrentActivationInfo(), false, true);
}

void USBGA_PlayAnimMontage::ClearAnimTaskDelegates(UAbilityTask_PlayMontageAndWait* Task)
{
	if (!Task) 
		return;

	Task->OnCancelled.RemoveAll(this);
	Task->OnInterrupted.RemoveAll(this);
	Task->OnBlendOut.RemoveAll(this);
	Task->OnCompleted.RemoveAll(this);

}
