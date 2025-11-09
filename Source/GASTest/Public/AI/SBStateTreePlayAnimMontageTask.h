#pragma once

#include "CoreMinimal.h"
#include "StateTreeTaskBase.h"
#include "StateTreeConditionBase.h"
#include "StateTreeInstanceData.h"
#include "AbilitySystemComponent.h"
#include "SBStateTreePlayAnimMontageTask.generated.h"


USTRUCT()
struct FStateTreePlayAnimMontageData
{
	GENERATED_BODY()
	
public:
	EStateTreeRunStatus OnEnterState(const FStateTreeExecutionContext& Context, const FStateTreePlayAnimMontageTask& TaskNode);
	void OnExitState(const FStateTreeExecutionContext& Context, EStateTreeRunStatus RunStatus);

	EStateTreeRunStatus TryPlayAnimation(TStateTreeInstanceDataStructRef<FStateTreePlayAnimMontageData> InstanceDataRef);

	EStateTreeRunStatus GetPendingTaskStatus() const { return PendingTaskStatus; }

public:
	UPROPERTY(EditAnywhere, Category = Context)
	TObjectPtr<AActor> CharacterActor = nullptr;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class USBGA_PlayAnimMontage> PlayAnimAbility;

	UPROPERTY(EditAnywhere, Category = Parameter)
	TSoftObjectPtr<class UAnimMontage> AnimMontageToPlay;

	UPROPERTY(EditAnywhere, Category = Parameter)
	float PlayRate = 1.0f;

	// 양수 : 재생 횟수 ( 루프 구간이 있는 몽타주는 루프 구간을 카운팅 )
	// 0 : 몽타주 설정을 따라감
	// 음수 : 무한 루프
	UPROPERTY(EditAnywhere, Category = Parameter)
	int32 NumLoop = 1;

private:
	FGameplayAbilitySpecHandle AbilitySpecHandle;
	EStateTreeRunStatus PendingTaskStatus = EStateTreeRunStatus::Unset;
	FDelegateHandle GameplayAbilityDelegateHandle;
	bool bCanceledByMontageInterruption = false;
};


// GAS의 PlayAnimMontage Task를 실행시킨다.
USTRUCT(meta = (DisplayName = "Play Anim Montage", Category = "SB"))
struct FStateTreePlayAnimMontageTask : public FStateTreeTaskCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FStateTreePlayAnimMontageData;

protected:
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }

	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;
	virtual void ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;
	virtual EStateTreeRunStatus Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const override;
//
//#if WITH_EDITOR
//	//virtual FText GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting = EStateTreeNodeFormatting::Text) const override;
//	virtual FName GetIconName() const override
//	{
//		return FName("StateTreeEditorStyle|Node.Movement");
//	}
//	virtual FColor GetIconColor() const override
//	{
//		return UE::StateTree::Colors::Grey;
//	}
//#endif
};
