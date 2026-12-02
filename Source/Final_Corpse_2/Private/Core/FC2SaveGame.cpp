// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/FC2SaveGame.h"

#include "Kismet/GameplayStatics.h"

namespace
{
	const TCHAR* SaveSlotName = TEXT("FC2SaveSlot");
	constexpr int32 SaveUserIndex = 0;
}

int32 UFC2SaveGame::SubmitScore(int32 Score, bool& bIsNewHighScore)
{
	bIsNewHighScore = false;
	
	UFC2SaveGame* SaveGame = LoadOrCreate();
	if (!SaveGame) return Score;
	
	if (Score > SaveGame->HighScore)
	{
		SaveGame->HighScore = Score;
		bIsNewHighScore = true;
		UGameplayStatics::SaveGameToSlot(SaveGame, SaveSlotName, SaveUserIndex);
	}
	return SaveGame->HighScore;
}

int32 UFC2SaveGame::GetHighScore()
{
	UFC2SaveGame* SaveGame = LoadOrCreate();
	return SaveGame ? SaveGame->GetHighScore() : 0;
}

UFC2SaveGame* UFC2SaveGame::LoadOrCreate()
{
	if (UFC2SaveGame* Existing = Cast<UFC2SaveGame>(UGameplayStatics::LoadGameFromSlot(SaveSlotName, SaveUserIndex)))
	{
		return Existing;
	}
	return Cast<UFC2SaveGame>(UGameplayStatics::CreateSaveGameObject(UFC2SaveGame::StaticClass()));
}
