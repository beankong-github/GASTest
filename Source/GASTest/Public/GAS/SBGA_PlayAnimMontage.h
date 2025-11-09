// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "SBGA_PlayAnimMontage.generated.h"

/**
 * 
 */

USTRUCT()
struct FGameplayAbilityTargetData_PlayAnimMontage : public FGameplayAbilityTargetData
{
	GENERATED_BODY()
	
	UPROPERTY()
	TSoftObjectPtr<class UAnimMontage> AnimMontage = nullptr;

	// 양수 : 반복 횟수, 0 : 몽타주 설정값대로, 음수 : 무한 루프
	UPROPERTY()
	int32 NumLoop = 1;

	UPROPERTY()
	float PlayRate = 1.0f;

	UPROPERTY()
	FName SectionName = NAME_None;

	UPROPERTY()
	FName TaskName = NAME_None;

	UPROPERTY()
	bool bStopWhenAbilityEnds = true;
};

UCLASS()
class GASTEST_API USBGA_PlayAnimMontage : public UGameplayAbility
{
	GENERATED_BODY()
	
public:
	USBGA_PlayAnimMontage(const FObjectInitializer& ObjectInitializer);

	virtual void ActivateAbility(const struct FGameplayAbilitySpecHandle Handle, const struct FGameplayAbilityActorInfo* ActorInfo, const struct FGameplayAbilityActivationInfo ActivationInfo, const struct FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	
	bool PlayAnimMontage(class UAnimMontage* InMontageToPlay, float InPlayRate = 1.0f, const FName& InSectionName = NAME_None, const FName& InTaskName = NAME_None, bool InbStopWhenAbilityEnds = true);
	
protected:
	class UAbilityTask_PlayMontageAndWait* CreateAnimTask(FName TaskInstanceName, UAnimMontage* MontageToPlay, float InPlayRate = 1.f, FName InStartSection = NAME_None, bool InbStopWhenAbilityEnds = true, float AnimRootMotionTranslationScale = 1.f, float StartTimeSeconds = 0.f, bool bAllowInterruptAfterBlendOut = false);

	bool HandelEventData(const FGameplayEventData* TriggerEventData);
	
	UFUNCTION()
	void OnEndMontage();

	UFUNCTION()
	void EndAbilityWithMontage();

	UFUNCTION()
	void CancelAbilityWithMontage();

	void ClearAnimTaskDelegates(UAbilityTask_PlayMontageAndWait* Task);

protected:
	UPROPERTY()
	TObjectPtr<UAbilityTask_PlayMontageAndWait> CurrentAnimTask = nullptr;

	UAnimMontage* AnimMontage;
	float PlayRate = 1.0f;
	FName SectionName = NAME_None;
	FName TaskName = NAME_None;
	bool bStopWhenAbilityEnds = true;
	int32 NumLoop = 1;
};
