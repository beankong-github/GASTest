// Fill out your copyright notice in the Description page of Project Settings.


#include "Widget/SBInventoryItemWidget.h"
#include "Game/SBGameInstance.h"
#include "Data/ItemData.h"
#include "CommonLazyImage.h"
#include "CommonTextBlock.h"

void USBInventoryItemWidget::SetItemsData(struct FItemUIInfo* ItemData, int32 Count)
{
	if(ItemImage)
		ItemImage->SetBrushFromSoftTexture(ItemData->Image);

	if (ItemCount)
		ItemCount->SetText(FText::FromString(FString::FromInt(Count)));
}

void USBInventoryItemWidget::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	UItemListItemData* Data = Cast<UItemListItemData>(ListItemObject);
	if (!Data)
		return;

	SetItemsData(Data->ItemUIInfo, Data->Count);
}
