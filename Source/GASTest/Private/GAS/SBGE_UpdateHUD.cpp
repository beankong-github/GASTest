// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/SBGE_UpdateHUD.h"
#include "Game/SBGameplayTags.h"

USBGE_UpdateHUD::USBGE_UpdateHUD(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	CachedAssetTags.AddTag(SBGameplayTag::GE_UpdateHUD);
}
