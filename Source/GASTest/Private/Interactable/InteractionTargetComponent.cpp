// Fill out your copyright notice in the Description page of Project Settings.


#include "Interactable/InteractionTargetComponent.h"
#include "Game/SBGameInstance.h"
#include "AbilitySystemInterface.h"
#include "AbilitySystemComponent.h"

UInteractionTargetComponent::UInteractionTargetComponent(const FObjectInitializer& ObjectInitializer /*= FObjectInitializer::Get()*/)
	:Super(ObjectInitializer)
{
}

bool UInteractionTargetComponent::CanInteract_Server(const AActor* Interactor, FText& OutFailReason) const
{
	// 인터렉션 가능 여부는 서버에서만 검사한다.
	if(!Interactor || GetNetMode() == ENetMode::NM_Client)
		return false;

	// 상호작용 하고자 하는 액터가 ASC가 없다면 인터렉션 할 수 없다.
	const IAbilitySystemInterface* AbilityActor = Cast<IAbilitySystemInterface>(Interactor);
	if(!AbilityActor)
	{
		return false;
	}

	UAbilitySystemComponent* ASC = AbilityActor->GetAbilitySystemComponent();
	if (!ASC)
	{
		return false;
	}

	// Spec을 기반으로 현재 Interaction이 가능한지 검사해서 반환한다
	return InteractionSpec.EvaluateStartCondition(ASC->GetOwnedGameplayTags(), TargetTags);

}

const FSBInteractionSpec* UInteractionTargetComponent::GetInteractionSpec() const
{
	return &InteractionSpec;
}

bool UInteractionTargetComponent::ExecuteInteraction(AActor* Interactor)
{
	// 실행은 서버에서만 가능하다.
	FText FaileReason;
	if(!CanInteract_Server(Interactor, FaileReason))
		return false;


	// 상호작용 하고자 하는 액터가 ASC가 없다면 인터렉션 할 수 없다.
	const IAbilitySystemInterface* AbilityActor = Cast<IAbilitySystemInterface>(Interactor);
	if (!AbilityActor)
	{
		return false;
	}
	
	UAbilitySystemComponent* ASC = AbilityActor->GetAbilitySystemComponent();
	if(!ASC)
	{
		return false;
	}

	InteractionEventData.Instigator = Interactor;
	InteractionEventData.Target = GetOwner();
	InteractionEventData.InstigatorTags = ASC->GetOwnedGameplayTags();
	InteractionEventData.TargetTags = TargetTags;
	InteractionEventData.TargetData = TargetDataHandle;

	ASC->HandleGameplayEvent(GameplayEventTag ,&InteractionEventData);
		
	return true;
}

void UInteractionTargetComponent::CancelInteraction(AActor* Interactor)
{

}

void UInteractionTargetComponent::GetGrantAbilities(TArray<TSubclassOf<class UGameplayAbility>>& Out) const
{
	Out = Abilities;
}

void UInteractionTargetComponent::SetTargetData(FGameplayAbilityTargetDataHandle EventTargetData)
{
	TargetDataHandle = EventTargetData;
}

