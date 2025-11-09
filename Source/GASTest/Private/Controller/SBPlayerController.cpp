// Fill out your copyright notice in the Description page of Project Settings.
#include "Controller/SBPlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "CommonInputSubsystem.h"
#include "Character/SBPlayerCharacter.h"
#include "InputMappingContext.h"
#include "AbilitySystemComponent.h"
#include "Widget/SBCommonUserWidget.h"


FText ASBPlayerController::GetInputActionKeyName(EInputAction InputType)
{
	if (!IsLocalController())
		return FText();

	// 키 이름 캐시된거 있으면 찾아서 반환
	if (CachedInputActionKeyName.Contains(InputType))
		return CachedInputActionKeyName[InputType];

	UCommonInputSubsystem* CommonInputSubsystem = UCommonInputSubsystem::Get(GetLocalPlayer());
	if (CommonInputSubsystem)
	{
		ECommonInputType CurrentInputType = CommonInputSubsystem->GetCurrentInputType();

		UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
		if (Subsystem)
		{
			TObjectPtr<UInputAction> TargetInputAction = GetInputAction(InputType);
			const TArray<FKey>& BoundKeys = Subsystem->QueryKeysMappedToAction(TargetInputAction);

			FText KeyDisplayName;
			for (const FKey& Key : BoundKeys)
			{
				// Check if the key matches the current input device type
				if (CurrentInputType == ECommonInputType::Gamepad && Key.IsGamepadKey())
				{
					KeyDisplayName = Key.GetDisplayName();
					break;
				}
				else if (CurrentInputType == ECommonInputType::MouseAndKeyboard)
				{
					KeyDisplayName = Key.GetDisplayName();
					break;
				}
			}
			CachedInputActionKeyName.Add(InputType, KeyDisplayName);
			return KeyDisplayName;
		}
	}

	return FText();
}

void ASBPlayerController::BeginPlay()
{
	Super::BeginPlay();
}

void ASBPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (ULocalPlayer* player = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* SubSystem = player->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (MappingContext)
			{
				SubSystem->AddMappingContext(MappingContext, 0);
			}
		}

		if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent))
		{
			for (const auto& IA : InputActionMap)
			{
				switch (IA.Key)
				{
					case EInputAction::Move:
						EnhancedInput->BindAction(IA.Value, ETriggerEvent::Triggered, this, &ASBPlayerController::OnMoveInput);
						break;
					case EInputAction::Look:
						EnhancedInput->BindAction(IA.Value, ETriggerEvent::Triggered, this, &ASBPlayerController::OnLookInput);
						break;
					case EInputAction::Interact:
						EnhancedInput->BindAction(IA.Value, ETriggerEvent::Started, this, &ASBPlayerController::OnInteractInput);
						break;
					default:
						break;
				}
			}
		}
	}
}

void ASBPlayerController::AcknowledgePossession(class APawn* P)
{
	Super::AcknowledgePossession(P);

	// client - ASC 초기화
	ASBCharacter* SBCharacter = Cast<ASBCharacter>(P);
	if (SBCharacter)
	{
		SBCharacter->GetAbilitySystemComponent()->InitAbilityActorInfo(SBCharacter, SBCharacter);
		if (IsLocalController() && !HUDWidget && HUDWidgetClass)
		{
			HUDWidget = CreateWidget<USBCommonUserWidget>(this, HUDWidgetClass, "CommonHUD");
			HUDWidget->SetPlayerController(this);
			SBCharacter->OnInteractionTargetListChanged.AddUObject(HUDWidget, &USBCommonUserWidget::SetInteractionPrompt);
			SBCharacter->OnLocalCharacterItemsChanged.AddUObject(HUDWidget, &USBCommonUserWidget::SetItems);
			HUDWidget->AddToViewport();
		}
	}
}

void ASBPlayerController::OnMoveInput(const FInputActionValue& value)
{
	FVector2D Input = value.Get<FVector2D>();

	if (APawn* ControlledPawn = GetPawn())
	{
		ControlledPawn->AddMovementInput(ControlledPawn->GetActorForwardVector(), Input.Y);
		ControlledPawn->AddMovementInput(ControlledPawn->GetActorRightVector(), Input.X);
	}
}

void ASBPlayerController::OnLookInput(const FInputActionValue& value)
{
	FVector2D Input = value.Get<FVector2D>();

	AddYawInput(Input.X);
	AddPitchInput(Input.Y);
}

void ASBPlayerController::OnInteractInput()
{
	if (ASBPlayerCharacter* player = Cast<ASBPlayerCharacter>(GetPawn()))
	{
		player->ServerInteract();
	}
}
