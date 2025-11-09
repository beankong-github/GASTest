// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/SBGameInstance.h"
#include "Data/ItemData.h"

class UItemDataMap* USBGameInstance::GetItemDataMap()
{
    if (ItemDataMap.IsNull())
        return nullptr;

    return ItemDataMap.LoadSynchronous();

}
