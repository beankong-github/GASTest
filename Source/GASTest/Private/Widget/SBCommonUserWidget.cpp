// Fill out your copyright notice in the Description page of Project Settings.


#include "Widget/SBCommonUserWidget.h"
#include "EnhancedInputSubsystems.h"
#include "Controller/SBPlayerController.h"
#include "Character/SBCharacter.h"
#include "CommonTextBlock.h"
#include "Widget/SBInventoryItemWidget.h"
#include "CommonListView.h"
#include "Data/ItemData.h"
#include "Game/SBGameInstance.h"
#include "Data/SBInteractionSpec.h"
#include "Interactable/SBInteractableTargetInterface.h"

void USBCommonUserWidget::SetInteractionPrompt(TScriptInterface<ISBInteractableTargetInterface> InteractionTarget)
{
	if (!InteractionPromptText)
		return;

	if (InteractionTarget == nullptr)
	{
		InteractionPromptText->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	if(PlayerController == nullptr)
	{
		InteractionPromptText->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	FText BindingKeyName;
	FText InteractionPrompt;
	const FSBInteractionSpec* InteractionSpec = InteractionTarget->GetInteractionSpec();
	if(InteractionSpec)
	{
		InteractionPrompt = InteractionSpec->InteractionPrompt;
	}

	ASBPlayerController* Controller = Cast<ASBPlayerController>(PlayerController);
	if(Controller)
	{
		BindingKeyName = Controller->GetInputActionKeyName(EInputAction::Interact);
	}
	

	// TextBox 활성화
	InteractionPromptText->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	InteractionPromptText->SetText(FText::Format(FText::FromString(TEXT("Press {0} to {1}")), BindingKeyName, InteractionPrompt));
}

void USBCommonUserWidget::SetItems(TArray<class UItemListItemData*> ItemTags)
{
	if (!ItemListView)
		return;

	// ListView 초기화
	ItemListView->ClearListItems();
	if (const USBGameInstance* gameInstance = Cast<USBGameInstance>(GetGameInstance()))
	{
		UItemDataMap* ItemDataMap = Cast<UItemDataMap>(gameInstance->ItemDataMap.LoadSynchronous());

		if (!ItemDataMap)
			return;

		for (const auto& Item : ItemTags)
		{
			ItemListView->AddItem(Item);
		}
	}
}

void USBCommonUserWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (InteractionPromptText)
	{
		InteractionPromptText->SetVisibility(ESlateVisibility::Collapsed);
	}
}


