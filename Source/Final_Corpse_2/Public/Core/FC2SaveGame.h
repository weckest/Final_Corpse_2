// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "FC2SaveGame.generated.h"

/**
 * 
 */
UCLASS()
class FINAL_CORPSE_2_API UFC2SaveGame : public USaveGame
{
	GENERATED_BODY()
	
public:
	UPROPERTY()
	int32 HighScore = 0;
	
	static int32 SubmitScore(int32 Score, bool& bIsNewHighScore);
	
	static int32 GetHighScore();
	
private:
	static UFC2SaveGame* LoadOrCreate();
};
