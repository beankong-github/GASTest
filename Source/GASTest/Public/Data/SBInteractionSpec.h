// SBInteractionSpec.h

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "SBInteractionSpec.generated.h"

UENUM(BlueprintType)
enum class EInteractionPriority : uint8
{
	Low       UMETA(DisplayName="Low"),
	Normal    UMETA(DisplayName="Normal"),
	High      UMETA(DisplayName="High"),
	ExtraHigh UMETA(DisplayName="Extra High")
};

USTRUCT(BlueprintType)
struct FSBInteractionStartCondition
{
	GENERATED_BODY()

	/** 상호작용 시도자(Interactor) 조건 */
	UPROPERTY(EditDefaultsOnly, Category="Condition")
	FGameplayTagQuery InteractorRequireQuery;

	UPROPERTY(EditDefaultsOnly, Category="Condition")
	FGameplayTagQuery InteractorBlockQuery;

	/** 타깃(문/아이템 등)의 상태 조건 */
	UPROPERTY(EditDefaultsOnly, Category="Condition")
	FGameplayTagQuery TargetRequireQuery;

	UPROPERTY(EditDefaultsOnly, Category="Condition")
	FGameplayTagQuery TargetBlockQuery;

};

USTRUCT(BlueprintType)
struct FSBInteractionSpec
{
	GENERATED_BODY()

public:
	/** 0이면 즉시형, >0이면 시간형(Task) */
	UPROPERTY(EditDefaultsOnly)
	float Duration = 0.0f;

	/** 상호작용 허용 거리 */
	UPROPERTY(EditDefaultsOnly, meta=(ClampMin="0.0"))
	float Range = 150.0f;

	UPROPERTY(EditDefaultsOnly)
	FText InteractionPrompt;

	UPROPERTY(EditDefaultsOnly)
	EInteractionPriority Priority = EInteractionPriority::Normal;

	UPROPERTY(EditDefaultsOnly)
	FSBInteractionStartCondition StartCondition;

public:
	bool EvaluateStartCondition(
		const FGameplayTagContainer& InteractorTags,
		const FGameplayTagContainer& TargetTags) const;

};
