#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "ItemData.generated.h"

USTRUCT()
struct FItemUIInfo
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly)
	FText ItemName;

	UPROPERTY(EditDefaultsOnly)
	FText Description;

	UPROPERTY(EditDefaultsOnly)
	TSoftObjectPtr<UTexture> Image;
};


UCLASS()
class UItemListItemData : public UObject
{
	GENERATED_BODY()

public:
	FItemUIInfo* ItemUIInfo;

	int32 Count;
};

UCLASS()
class UItemDataMap : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	virtual FPrimaryAssetId GetPrimaryAssetId() const override { return  FPrimaryAssetId("ItemDataMap", GetFName()); };
public:
	 UPROPERTY(EditAnywhere)
     TMap<FGameplayTag, FItemUIInfo> ItemUIDatas;

};

