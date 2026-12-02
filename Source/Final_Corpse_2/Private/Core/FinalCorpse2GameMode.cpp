// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/FinalCorpse2GameMode.h"
#include "Character/BaseCharacter.h"
#include "Engine/World.h"

AFinalCorpse2GameMode::AFinalCorpse2GameMode()
{
	DefaultPawnClass = ABaseCharacter::StaticClass();
}

float AFinalCorpse2GameMode::GetDifficultyMultiplier() const
{
	return 1.0f + GetMinutesElapsed() * DifficultyPerMinute;
}

float AFinalCorpse2GameMode::GetRewardMultiplier() const
{
	return 1.0f + GetMinutesElapsed() * RewardPerMinute;
}

float AFinalCorpse2GameMode::GetMinutesElapsed() const
{
	return GetWorld() ? GetWorld()->GetTimeSeconds() / 60.0f : 0.0f;
}
