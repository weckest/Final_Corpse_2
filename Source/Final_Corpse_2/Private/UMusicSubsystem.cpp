// Fill out your copyright notice in the Description page of Project Settings.


#include "UMusicSubsystem.h"

#include "TimerManager.h"
#include "Components/AudioComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

void UUMusicSubsystem::PlayMusic(USoundBase* NewTrack)
{
	if (!NewTrack) return;
	
	if (!MusicTrack)
	{
		MusicTrack = UGameplayStatics::CreateSound2D(
			GetWorld(),
			NewTrack,
			1.0f,
			1.0f,
			0.0f,
			nullptr,
			true,
			false
		);
	} else
	{
		MusicTrack->SetSound(NewTrack);
	}
	
}

void UUMusicSubsystem::SetMusicVolume(float NewVolume)
{
	if (MusicTrack && MusicTrack->IsPlaying())
	{
		MusicTrack->AdjustVolume(0.0f, FMath::Clamp(NewVolume, 0.0f, 1.0f));
	}
}

void UUMusicSubsystem::SetFilterActive(bool bEnable)
{
	if (!MusicTrack) return;
	
	TargetFreq = bEnable ? 600.0f : 20000.0f;
	MusicTrack->SetLowPassFilterEnabled(true);
	
	GetGameInstance()->GetTimerManager().SetTimer(SweepHandle, [this, bEnable]()
	{
		if (!MusicTrack) return;
		
		float Step = (19400.0f / FMath::Max(2.0f, 0.01f)) * 0.02f;
		CurrentFreq = FMath::FInterpConstantTo(CurrentFreq, TargetFreq, 0.02f, Step);
		MusicTrack->SetLowPassFilterFrequency(CurrentFreq);
		
		if (FMath::IsNearlyEqual(CurrentFreq, TargetFreq, 1.0f))
		{
			GetGameInstance()->GetTimerManager().ClearTimer(SweepHandle);
			MusicTrack->SetLowPassFilterEnabled(bEnable);
		}
	}, 0.02f, true);
}
