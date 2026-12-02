// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FinalCorpse2GameMode.generated.h"

/**
 * 
 */
UCLASS()
class FINAL_CORPSE_2_API AFinalCorpse2GameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	AFinalCorpse2GameMode();
	
	UFUNCTION(BlueprintPure, Category = "Difficulty")
	float GetDifficultyMultiplier() const;
	
	UFUNCTION(BlueprintPure, Category = "Difficulty")
	float GetRewardMultiplier() const;
	
	virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;
	
	
	
protected:
	
	UPROPERTY(EditDefaultsOnly, Category = "Difficulty", meta = (ClampMin = "0"))
	float DifficultyPerMinute = 0.05f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Difficulty", meta = (ClampMin = "0"))
	float RewardPerMinute = 0.03f;
	
private:
	float GetMinutesElapsed() const;
};
