// Fill out your copyright notice in the Description page of Project Settings.


#include "Audio/UMusicSubsystem.h"

#include "TimerManager.h"
#include "Components/AudioComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

void UUMusicSubsystem::PlayMusic(USoundBase* NewTrack)
{
	if (!NewTrack)
	{
		UE_LOG(LogTemp, Warning, TEXT("PlayMusic was called without a sound track."));
		return;
	}

	if (MusicTrack && MusicTrack->GetSound() == NewTrack && MusicTrack->IsPlaying())
	{
		return;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		UE_LOG(LogTemp, Error, TEXT("PlayMusic could not find a world to play '%s' in."), *GetNameSafe(NewTrack));
		return;
	}
	
	if (!MusicTrack)
	{
		MusicTrack = UGameplayStatics::SpawnSound2D(
			World,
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
		MusicTrack->Stop();
		MusicTrack->SetSound(NewTrack);
		MusicTrack->Play();
	}

	if (!MusicTrack)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to create an audio component for '%s'."), *GetNameSafe(NewTrack));
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("Playing music track '%s' (playing: %s)."),
		*GetNameSafe(NewTrack),
		MusicTrack->IsPlaying() ? TEXT("true") : TEXT("false"));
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
