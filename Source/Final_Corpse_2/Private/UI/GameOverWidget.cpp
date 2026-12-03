// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/GameOverWidget.h"

#include "Audio/MusicSubsystem.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Core/FC2SaveGame.h"
#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "PhysicsField/PhysicsFieldComponent.h"

void UGameOverWidget::ShowResults(int32 FinalScore, float SecondsSurvived)
{
	if (ScoreText)
	{
		ScoreText->SetText(FText::FromString(FString::Printf(TEXT("Your Score:\n%d"), FinalScore)));
	}

	if (TimeText)
	{
		const int32 total = FMath::FloorToInt(SecondsSurvived);
		TimeText->SetText(FText::FromString(FString::Printf(TEXT("Time Survived:\n %d:%02d"), total / 60, total % 60)));
	}
	
	if (HighScoreText)
	{
		bool bIsNewHighScore = false;
		const int32 Best = UFC2SaveGame::SubmitScore(FinalScore, bIsNewHighScore);
		
		HighScoreText->SetText(FText::FromString(bIsNewHighScore
			? FString::Printf(TEXT("New High Score:\n %d"), Best)
			: FString::Printf(TEXT("High Score:\n %d"), Best)));
	}
}

void UGameOverWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (GO_Button)
	{
		GO_Button->OnClicked.AddDynamic(this, &UGameOverWidget::OnButtonClicked);
	}
	
	//GetScore, GetHighScore, SaveHighScoreIfHighScore
	
	
	
}

void UGameOverWidget::OnButtonClicked()
{
	if (UGameInstance* GameInstance = GetGameInstance())
	{
		if (UMusicSubsystem* MusicSubsystem = GameInstance->GetSubsystem<UMusicSubsystem>())
		{
			MusicSubsystem->SetFilterActive(false);
		}
	}
	
	UGameplayStatics::OpenLevel(this, MainMenuLevelName);
}
