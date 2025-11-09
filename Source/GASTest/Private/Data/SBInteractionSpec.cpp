#include "Data/SBInteractionSpec.h"

bool FSBInteractionSpec::EvaluateStartCondition(const FGameplayTagContainer& InteractorTags, const FGameplayTagContainer& TargetTags) const
{	
	// Require: 매치해야 통과. 쿼리가 비어 있으면 검사 생략.
	if (!StartCondition.InteractorRequireQuery.IsEmpty() && !StartCondition.InteractorRequireQuery.Matches(InteractorTags))
		return false;
	if (!StartCondition.TargetRequireQuery.IsEmpty() && !StartCondition.TargetRequireQuery.Matches(TargetTags))
		return false;

	// Block: 매치되면 실패. 쿼리가 비어 있으면 검사 생략.
	if (!StartCondition.InteractorBlockQuery.IsEmpty() && StartCondition.InteractorBlockQuery.Matches(InteractorTags))
		return false;
	if (!StartCondition.TargetBlockQuery.IsEmpty() && StartCondition.TargetBlockQuery.Matches(TargetTags))
		return false;

	return true;
}
