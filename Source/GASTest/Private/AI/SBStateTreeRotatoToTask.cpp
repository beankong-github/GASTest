#include "AI/SBStateTreeRotatoToTask.h"
#include "StateTreeExecutionContext.h"
#include "AIController.h"
#include "GameFrameWork/Actor.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(SBStateTreeRotatoToTask)

EStateTreeRunStatus FStateTreeRatateTo::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	if (!InstanceData.RotateActor)
	{
		UE_VLOG(Context.GetOwner(), LogStateTree, Error, TEXT("FStateTreeRatateTo failed since AIController is missing."));
		return EStateTreeRunStatus::Failed;
	}

	InstanceData.PrevRotationValue = InstanceData.RotateActor->GetActorRotation();

	return EStateTreeRunStatus::Running;
}

EStateTreeRunStatus FStateTreeRatateTo::Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const
{
	const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	
	
	FRotator Current = InstanceData.RotateActor->GetActorRotation();
	FRotator RotateTo = InstanceData.PrevRotationValue + InstanceData.RotateTo.Rotation();

	if (RotateTo.Equals(Current, 0.1f))
	{
		return EStateTreeRunStatus::Succeeded;
	}

	InstanceData.RotateActor->SetActorRotation(FMath::RInterpTo(Current, RotateTo, DeltaTime, InstanceData.Speed));
	return EStateTreeRunStatus::Running;
}

#if WITH_EDITOR
FText FStateTreeRatateTo::GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting /*= EStateTreeNodeFormatting::Text*/) const
{
	const FInstanceDataType* InstanceData = InstanceDataView.GetPtr<FInstanceDataType>();
	check(InstanceData);

	FText TargetValue = BindingLookup.GetBindingSourceDisplayName(FStateTreePropertyPath(ID, GET_MEMBER_NAME_CHECKED(FInstanceDataType, RotateActor)), Formatting);
	if (TargetValue.IsEmpty())
	{
		TargetValue = BindingLookup.GetBindingSourceDisplayName(FStateTreePropertyPath(ID, GET_MEMBER_NAME_CHECKED(FInstanceDataType, RotateTo)), Formatting);
		TargetValue = BindingLookup.GetBindingSourceDisplayName(FStateTreePropertyPath(ID, GET_MEMBER_NAME_CHECKED(FInstanceDataType, Speed)), Formatting);
	}

	return FText::FromString(TEXT("Roatate to"));
}
#endif // WITH_EDITOR

#undef LOCTEXT_NAMESPACE