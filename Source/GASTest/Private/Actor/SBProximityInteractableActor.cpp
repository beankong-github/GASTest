// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/SBProximityInteractableActor.h"
#include "Components/SphereComponent.h"
#include "AbilitySystemComponent.h"
#include "Interactable/InteractionTargetComponent.h"
#include "Data/SBInteractionSpec.h"
#include "Character/SBCharacter.h"

// Sets default values
ASBProximityInteractableActor::ASBProximityInteractableActor()
{
	// Interaction Trigger
	InteractionTriggerComponent = CreateDefaultSubobject<USphereComponent>(TEXT("InteractAreaTrigger"));
	RootComponent = InteractionTriggerComponent;
	InteractionTriggerComponent->OnComponentBeginOverlap.AddDynamic(this, &ASBProximityInteractableActor::OnBeginOverlap);
	InteractionTriggerComponent->OnComponentEndOverlap.AddDynamic(this, &ASBProximityInteractableActor::OnEndOverlap);

	// 쿼리 전용 + Pawn만 오버랩
	InteractionTriggerComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	InteractionTriggerComponent->SetCollisionObjectType(ECC_WorldDynamic);
	InteractionTriggerComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	InteractionTriggerComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	InteractionTriggerComponent->SetGenerateOverlapEvents(true);
	InteractionTriggerComponent->SetCanEverAffectNavigation(false);

	// Interaction Target Component
	InteractionTargetComponent = CreateDefaultSubobject<UInteractionTargetComponent>(TEXT("ItneractionTargetComponent"));


	// 인터렉터블 액터는 리플리케이트 되어야 한다.
	bReplicates = true;
}

// Called when the game starts or when spawned
void ASBProximityInteractableActor::BeginPlay()
{
	Super::BeginPlay();
	if(InteractionTargetComponent && InteractionTriggerComponent)
	{
		const FSBInteractionSpec* InteractionSpec = InteractionTargetComponent->GetInteractionSpec();
		if(InteractionSpec)
			InteractionTriggerComponent->SetSphereRadius(InteractionSpec->Range);
	}
	
}

void ASBProximityInteractableActor::OnBeginOverlap(class UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtehrComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{

	ASBCharacter* Character = Cast<ASBCharacter>(OtherActor);
	if(Character && Character->IsLocallyControlled())
	{
		if (Character->GetAbilitySystemComponent())
		{
			Character->LocalRegisterInteractionTarget(InteractionTargetComponent);
		}
	}
}

void ASBProximityInteractableActor::OnEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	ASBCharacter* Character = Cast<ASBCharacter>(OtherActor);
	if (Character && Character->IsLocallyControlled())
	{
		Character->LocalUnregiaterInteractionTarget(InteractionTargetComponent);
	}
}

