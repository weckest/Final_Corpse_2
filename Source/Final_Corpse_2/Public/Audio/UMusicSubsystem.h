// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/TimerHandle.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UMusicSubsystem.generated.h"

class UAudioComponent;
class USoundEffectSubmixPreset;
class USoundSubmix;
class USoundBase;
/**
 * 
 */
UCLASS()
class FINAL_CORPSE_2_API UUMusicSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "Music")
	void PlayMusic(USoundBase* NewTrack);
	
	UFUNCTION(BlueprintCallable, Category = "Music")
	void SetMusicVolume(float NewVolume);
	
	UFUNCTION(BlueprintCallable, Category = "Music")
	void SetFilterActive(bool bEnable);
	
private:
	UPROPERTY(Transient)
	TObjectPtr<UAudioComponent> MusicTrack;
	
	FTimerHandle SweepHandle;
	
	float TargetFreq, CurrentFreq;
	
};
