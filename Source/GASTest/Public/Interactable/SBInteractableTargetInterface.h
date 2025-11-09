// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "SBInteractableTargetInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class USBInteractableTargetInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class GASTEST_API ISBInteractableTargetInterface
{
	GENERATED_BODY()

public:
	// 서버 권위 검사(잠금, 키 보유, 쿨다운, 동시사용 등)
	virtual bool CanInteract_Server(const AActor* Interactor, FText& OutFailReason) const = 0;

	virtual const struct FSBInteractionSpec* GetInteractionSpec() const = 0;
	
	virtual bool ExecuteInteraction(AActor* Interactor) = 0;	// 이벤트 발생
	
	virtual void CancelInteraction(AActor* Interactor) {};

	// 인터렉션 전 부여하는 Ability가 있다면 전달한다.
	virtual void GetGrantAbilities(TArray<TSubclassOf<class UGameplayAbility>>& Out) const {};

};

