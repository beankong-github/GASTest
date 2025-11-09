// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SBCharacter.h"
#include "SBPlayerCharacter.generated.h"

/**
 */
UCLASS()
class GASTEST_API ASBPlayerCharacter : public ASBCharacter
{
	GENERATED_BODY()
	
public:
	ASBPlayerCharacter();

protected:
	virtual void PostInitializeComponents() override;
};
