// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "SBGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class GASTEST_API USBGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:	
	UFUNCTION()
	class UItemDataMap* GetItemDataMap();

public:
	UPROPERTY(EditAnywhere, Category = "SB")
	TSoftObjectPtr<class UItemDataMap> ItemDataMap;

};
