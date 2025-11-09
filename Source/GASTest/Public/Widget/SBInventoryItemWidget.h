// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "Blueprint/IUserObjectListEntry.h"
#include "SBInventoryItemWidget.generated.h"

UCLASS()
class GASTEST_API USBInventoryItemWidget : public UCommonUserWidget, public IUserObjectListEntry
{
	GENERATED_BODY()
	
public:
	void SetItemsData(struct FItemUIInfo* ItemData, int32 Count);

	virtual void NativeOnListItemObjectSet(UObject* ListItemObject) override;
private:
	UPROPERTY(meta=(BindWidget))
	class UCommonLazyImage* ItemImage;

	UPROPERTY(meta=(BindWidget))
	class UCommonTextBlock* ItemCount;

};
