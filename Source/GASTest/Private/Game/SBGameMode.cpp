// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/SBGameMode.h"
#include "Character/SBPlayerCharacter.h"
#include "Controller/SBPlayerController.h"

ASBGameMode::ASBGameMode()
	:Super()
{
	static ConstructorHelpers::FClassFinder<ASBPlayerCharacter> PlayerBPClass(TEXT("/Game/Subeen/Player/BP_PlayerCharacter"));
	if (PlayerBPClass.Succeeded())
	{
		DefaultPawnClass = PlayerBPClass.Class;
	}
	else
	{
		DefaultPawnClass = ASBPlayerCharacter::StaticClass();
	}
	PlayerControllerClass = ASBPlayerController::StaticClass();
	
	// TODO subeenyoo : GameState 추가
	

}
