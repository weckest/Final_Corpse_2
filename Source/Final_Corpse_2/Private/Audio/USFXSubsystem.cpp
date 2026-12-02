// Fill out your copyright notice in the Description page of Project Settings.


#include "Audio/USFXSubsystem.h"

#include "TimerManager.h"
#include "Audio/GameAudioSettings.h"
#include "Audio/UAudioLibrary.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Subsystems/GameInstanceSubsystem.h"

void USFXSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Cyan, FString::Printf(TEXT("Initialized")));
	}
	
	if (const UGameAudioSettings* Settings = GetDefault<UGameAudioSettings>())
	{
		SoundLibrary = Settings->MasterAudioLibrary.LoadSynchronous();
		
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Cyan, FString::Printf(TEXT("Loaded Library")));
		}
	}
}

USoundBase* USFXSubsystem::FindSound(FName SoundName) const
{
	if (!SoundLibrary)
	{
		UE_LOG(LogTemp, Error, TEXT("SoundLibrary is NULL"));
		return nullptr;
	}
	
	if (const TObjectPtr<USoundBase>* Sound = SoundLibrary->Sounds.Find(SoundName))
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Cyan, FString::Printf(TEXT("Found Sound")));
		}
		return Sound->Get();
		
	}
	
	UE_LOG(LogTemp, Error, TEXT("SoundName '%s' not found"), *SoundName.ToString());
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Cyan, FString::Printf(TEXT("Cant Find Sound")));
	}
	return nullptr;
}

void USFXSubsystem::PlaySFX2D(FName SoundName, float VolumeMultiplier, float PitchVariance)
{
	if (USoundBase* Sound = FindSound(SoundName))
	{
		
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Cyan, FString::Printf(TEXT("Triggered 2dSFX")));
		}
		
		const float FinalVolume = VolumeMultiplier * GlobalSFXVolume;
		const float FinalPitch = 1.0f + FMath::RandRange(-PitchVariance, PitchVariance);
		
		UGameplayStatics::PlaySound2D(GetGameInstance(), Sound, FinalVolume, FinalPitch);
	}
	
	
}

void USFXSubsystem::PlaySFXAtLocation(FName SoundName, FVector Location, float VolumeMultiplier, float PitchVariance)
{
	if (USoundBase* Sound = FindSound(SoundName))
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Cyan, FString::Printf(TEXT("Triggered 3dSFX")));
		}
		
		const float FinalVolume = VolumeMultiplier * GlobalSFXVolume;
		const float FinalPitch = 1.0f + FMath::RandRange(-PitchVariance, PitchVariance);
		
		if (SoundName == FName("BruteAttack"))
		{
			FTimerHandle TimerHandle;
			GetWorld()->GetTimerManager().SetTimer(TimerHandle, [this, Sound, Location, FinalVolume, FinalPitch]()
			{
				UGameplayStatics::PlaySoundAtLocation(GetGameInstance(), Sound, Location, FinalVolume, FinalPitch);
				
			}, 1.0f, false);
		} else
		{
			UGameplayStatics::PlaySoundAtLocation(GetGameInstance(), Sound, Location, FinalVolume, FinalPitch);
		}
	
		
	}
	

}

void USFXSubsystem::SetGlobalSFXVolume(float NewVolume)
{
	GlobalSFXVolume = FMath::Clamp(NewVolume, 0.f, 1.f);
}
