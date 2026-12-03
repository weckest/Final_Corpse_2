// Fill out your copyright notice in the Description page of Project Settings.


#include "Main Menu/MainMenuGameMode.h"

#include "Audio/MusicSubsystem.h"
#include "Engine/GameInstance.h"
#include "Main Menu/MainMenuPlayerController.h"

AMainMenuGameMode::AMainMenuGameMode()
{
	DefaultPawnClass = nullptr;
	
	PlayerControllerClass = AMainMenuPlayerController::StaticClass();
}

void AMainMenuGameMode::BeginPlay()
{
	Super::BeginPlay();
	
	if (UGameInstance* GameInstance = GetGameInstance())
	{
		if (UMusicSubsystem* MusicSubsystem = GameInstance->GetSubsystem<UMusicSubsystem>())
		{
			MusicSubsystem->PlayMusic("MainMenu");
		}
	}
}
