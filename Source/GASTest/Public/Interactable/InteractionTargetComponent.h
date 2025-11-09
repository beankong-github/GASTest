// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SBInteractableTargetInterface.h"
#include "GameplayTagContainer.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "Data/SBInteractionSpec.h"
#include "InteractionTargetComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class GASTEST_API UInteractionTargetComponent : public UActorComponent, public ISBInteractableTargetInterface
{
	GENERATED_BODY()

public:	
	UInteractionTargetComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	virtual bool CanInteract_Server(const AActor* Interactor, FText& OutFailReason) const override;
	
	virtual const struct FSBInteractionSpec* GetInteractionSpec() const override;

	virtual bool ExecuteInteraction(AActor* Interactor);	// 이벤트 발생

	virtual void CancelInteraction(AActor* Interactor);

	// 인터렉션 전 부여하는 Ability가 있다면 전달한다.
	virtual void GetGrantAbilities(TArray<TSubclassOf<class UGameplayAbility>>& Out) const override;

	void SetTargetData(FGameplayAbilityTargetDataHandle EventTargetData);

protected:
	UPROPERTY(EditAnywhere, Category = "Interaction")
	FGameplayTag GameplayEventTag;

	UPROPERTY(EditAnywhere, Category = "Interaction")
	FSBInteractionSpec InteractionSpec;

	UPROPERTY(EditAnywhere)
	FGameplayTagContainer TargetTags;
	
	UPROPERTY(EditAnywhere)
	FGameplayAbilityTargetDataHandle TargetDataHandle;

	UPROPERTY(EditAnywhere)
	TArray<TSubclassOf<class UGameplayAbility>> Abilities;

private:
	UPROPERTY(Transient)
	FGameplayEventData InteractionEventData;
};
