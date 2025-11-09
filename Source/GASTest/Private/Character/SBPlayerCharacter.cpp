// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/SBPlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "AbilitySystemComponent.h"

ASBPlayerCharacter::ASBPlayerCharacter()
	:Super()
{
	if (USkeletalMeshComponent* MeshComp = GetMesh())
	{
		static ConstructorHelpers::FObjectFinder<USkeletalMesh> MeshRef(TEXT("/Game/Characters/Player/Player.Player"));
		if (MeshRef.Succeeded())
			MeshComp->SetSkeletalMesh(MeshRef.Object);

		static ConstructorHelpers::FObjectFinder<UAnimBlueprint> AnimBPRef(TEXT("/Game/Characters/Player/ABP_Player.ABP_Player"));
		if (AnimBPRef.Succeeded() && AnimBPRef.Object->GeneratedClass)
			MeshComp->SetAnimInstanceClass(AnimBPRef.Object->GeneratedClass);
	}

	// ASC Replication 모드 설정
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->SetIsReplicated(true);
		AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	}
	// TODO subeenyoo : AI EGameplayEffectReplicationMode::Minimal 로 설정하기
}


void ASBPlayerCharacter::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}
