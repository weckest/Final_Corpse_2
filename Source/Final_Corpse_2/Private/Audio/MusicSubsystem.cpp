// Fill out your copyright notice in the Description page of Project Settings.


#include "Audio/MusicSubsystem.h"

#include "TimerManager.h"
#include "Audio/GameAudioSettings.h"
#include "Audio/UAudioLibrary.h"
#include "Audio/USFXSubsystem.h"
#include "Components/AudioComponent.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

void UMusicSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	
	if (const UGameAudioSettings* Settings = GetDefault<UGameAudioSettings>())
	{
		TrackLibrary = Settings->MasterAudioLibrary.LoadSynchronous();
	}
}

USoundBase* UMusicSubsystem::FindTrack(FName TrackName) const
{
	if (!TrackLibrary)
	{
		UE_LOG(LogTemp, Error, TEXT("TrackLibrary was not found."));
		return nullptr;
	}
	
	if (const TObjectPtr<USoundBase>* Track = TrackLibrary->Tracks.Find(TrackName))
	{
		return Track->Get();
	}
	
	UE_LOG(LogTemp, Error, TEXT("Could not find track '%s'."), *TrackName.ToString());
	return nullptr;
}

void UMusicSubsystem::PlayMusic(FName TrackName)
{
	if (!TrackLibrary) return;
	
	TObjectPtr<USoundBase>* FoundTrack = TrackLibrary->Tracks.Find(TrackName);
	if (!FoundTrack || !(*FoundTrack)) return;
	
	if (MusicTrack && MusicTrack->GetSound() == *FoundTrack && MusicTrack->IsPlaying())
	{
		return;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		UE_LOG(LogTemp, Error, TEXT("PlayMusic could not find a world to play '%s' in."), *GetNameSafe(*FoundTrack));
		return;
	}
	
	if (!MusicTrack)
	{
		MusicTrack = UGameplayStatics::SpawnSound2D(
			World,
			*FoundTrack,
			GlobalMusicVolume,
			1.0f,
			0.0f,
			nullptr,
			true,
			false
		);
	} else
	{
		MusicTrack->Stop();
		MusicTrack->SetSound(*FoundTrack);
		MusicTrack->Play();
	}
	
	MusicTrack->AdjustVolume(0.0f, FMath::Max(GlobalMusicVolume, 0.001f));
	MusicTrack->SetVolumeMultiplier(GlobalMusicVolume);

	if (!MusicTrack)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to create an audio component for '%s'."), *GetNameSafe(*FoundTrack));
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("Playing music track '%s' (playing: %s)."),
		*GetNameSafe(*FoundTrack),
		MusicTrack->IsPlaying() ? TEXT("true") : TEXT("false"));
}

void UMusicSubsystem::SetMusicVolume(float NewVolume)
{
	
	if (MusicTrack && MusicTrack->IsPlaying())
	{
		MusicTrack->AdjustVolume(0.0f, FMath::Clamp(NewVolume, 0.0001f, 1.0f));
	}
	GlobalMusicVolume = NewVolume;
}

void UMusicSubsystem::SetFilterActive(bool bEnable)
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
