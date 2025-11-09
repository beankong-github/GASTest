// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "SBCommonUserWidget.generated.h"

/**
 * 
 */
UCLASS()
class GASTEST_API USBCommonUserWidget : public UCommonUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION()
	void SetInteractionPrompt(TScriptInterface<ISBInteractableTargetInterface> InteractionTarget);

	UFUNCTION()
	void SetItems(TArray<class UItemListItemData*> ItemTags);

	UFUNCTION()
	void SetPlayerController(class APlayerController* Controller) 
	{
		PlayerController = Controller;
	}

protected:
	virtual void NativeConstruct() override;

protected:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<class UCommonTextBlock> InteractionPromptText;
	
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<class UCommonListView> ItemListView;

	UPROPERTY()
	APlayerController* PlayerController;
};
