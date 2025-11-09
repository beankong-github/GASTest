// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "SBPlayerController.generated.h"

struct FInputActionValue;

UENUM()
enum class EInputAction
{
	Move,
	Look,
	Interact,
	MAX
};


UCLASS()
class GASTEST_API ASBPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	FText GetInputActionKeyName(EInputAction InputType);

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	/** Called on the client to do local pawn setup after possession, before calling ServerAcknowledgePossession */
	virtual void AcknowledgePossession(class APawn* P) override;

	void OnMoveInput(const FInputActionValue& value);
	void OnLookInput(const FInputActionValue& value);
	void OnInteractInput();

	TObjectPtr<class UInputAction> GetInputAction(EInputAction IAType) const { return InputActionMap[IAType]; };

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputMappingContext> MappingContext = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TMap<EInputAction, TObjectPtr<class UInputAction>> InputActionMap;
	
	UPROPERTY()
	TMap<EInputAction, FText> CachedInputActionKeyName;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = HUD, Meta = (AllowPrivateAccess = "true"))
	TSubclassOf<class USBCommonUserWidget> HUDWidgetClass;

    TObjectPtr<class USBCommonUserWidget> HUDWidget;
};
