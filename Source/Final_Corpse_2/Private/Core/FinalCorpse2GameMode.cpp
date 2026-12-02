// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/FinalCorpse2GameMode.h"
#include "Character/BaseCharacter.h"
#include "Audio/UMusicSubsystem.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"

AFinalCorpse2GameMode::AFinalCorpse2GameMode()
{
	DefaultPawnClass = ABaseCharacter::StaticClass();

	static ConstructorHelpers::FObjectFinder<USoundBase> MainTheme(
		TEXT("/Game/Audio/Music/TFC2-MainTheme.TFC2-MainTheme"));
	if (MainTheme.Succeeded())
	{
		BackgroundMusic = MainTheme.Object;
	}
}

void AFinalCorpse2GameMode::BeginPlay()
{
	Super::BeginPlay();

	if (UGameInstance* GameInstance = GetGameInstance())
	{
		if (UUMusicSubsystem* MusicSubsystem = GameInstance->GetSubsystem<UUMusicSubsystem>())
		{
			MusicSubsystem->PlayMusic(BackgroundMusic);
		}
	}
}

float AFinalCorpse2GameMode::GetDifficultyMultiplier() const
{
	return 1.0f + GetMinutesElapsed() * DifficultyPerMinute;
}

float AFinalCorpse2GameMode::GetRewardMultiplier() const
{
	return 1.0f + GetMinutesElapsed() * RewardPerMinute;
}

AActor* AFinalCorpse2GameMode::ChoosePlayerStart_Implementation(AController* Player)
{
	// 1. Gather all PlayerStart actors in the level
	TArray<AActor*> PlayerStarts;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APlayerStart::StaticClass(), PlayerStarts);

	// 2. (Optional) Filter out invalid or taken spawn points here
	TArray<AActor*> ValidStarts;
	for (AActor* Start : PlayerStarts)
	{
		// Example: Filter by Actor Tag, or check if unobstructed
		if (Start && !Start->ActorHasTag(FName("Disabled")))
		{
			ValidStarts.Add(Start);
		}
	}

	// 3. Pick a random start from the valid list
	if (ValidStarts.Num() > 0)
	{
		int32 RandomIndex = FMath::RandRange(0, ValidStarts.Num() - 1);
		return ValidStarts[RandomIndex];
	}

	// Fallback to default engine behavior if none found
	return Super::ChoosePlayerStart_Implementation(Player);
}

float AFinalCorpse2GameMode::GetMinutesElapsed() const
{
	return GetWorld() ? GetWorld()->GetTimeSeconds() / 60.0f : 0.0f;
}
