// Fill out your copyright notice in the Description page of Project Settings.


#include "Audio/USFXSubsystem.h"

#include "Audio/GameAudioSettings.h"
#include "Audio/UAudioLibrary.h"
#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Subsystems/GameInstanceSubsystem.h"

void USFXSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	
	if (const UGameAudioSettings* Settings = GetDefault<UGameAudioSettings>())
	{
		SoundLibrary = Settings->MasterAudioLibrary.LoadSynchronous();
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
		return Sound->Get();
	}
	
	UE_LOG(LogTemp, Error, TEXT("SoundName '%s' not found"), *SoundName.ToString());
	return nullptr;
}

void USFXSubsystem::PlaySFX2D(FName SoundName, float VolumeMultiplier, float PitchVariance)
{
	if (USoundBase* Sound = FindSound(SoundName))
	{
		const float FinalVolume = VolumeMultiplier * GlobalSFXVolume;
		const float FinalPitch = 1.0f + FMath::RandRange(-PitchVariance, PitchVariance);
		
		UGameplayStatics::PlaySound2D(GetGameInstance(), Sound, FinalVolume, FinalPitch);
	}
	
	
}

void USFXSubsystem::PlaySFXAtLocation(FName SoundName, FVector Location, float VolumeMultiplier, float PitchVariance)
{
	if (USoundBase* Sound = FindSound(SoundName))
	{
		const float FinalVolume = VolumeMultiplier * GlobalSFXVolume;
		const float FinalPitch = 1.0f + FMath::RandRange(-PitchVariance, PitchVariance);
	
		UGameplayStatics::PlaySoundAtLocation(GetGameInstance(), Sound, Location, FinalVolume, FinalPitch);
	}
	

}

void USFXSubsystem::SetGlobalSFXVolume(float NewVolume)
{
	GlobalSFXVolume = FMath::Clamp(NewVolume, 0.f, 1.f);
}
