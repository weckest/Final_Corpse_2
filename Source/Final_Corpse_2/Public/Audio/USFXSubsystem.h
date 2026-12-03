// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "USFXSubsystem.generated.h"

class UAudioLibrary;
class USoundBase;
/**
 * 
 */
UCLASS()
class FINAL_CORPSE_2_API USFXSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	
	UFUNCTION(BlueprintCallable, Category = "Audio")
	void PlaySFX2D(FName SoundName, float VolumeMultiplier = 1.f, float PitchVariance = 0.05f);
	
	UFUNCTION(BlueprintCallable, Category = "Audio")
	void PlaySFXAtLocation(FName SoundName, FVector Location, float VolumeMultiplier = 1.f, float PitchVariance = 0.05f);
	
	UFUNCTION(BlueprintCallable, Category = "Audio")
	float GetGlobalSFXVolume() const {return GlobalSFXVolume;}
	
	UFUNCTION(BlueprintCallable, Category = "Audio")
	void SetGlobalSFXVolume(float NewVolume);
	
private:
	USoundBase* FindSound(FName SoundName) const;
	
	UPROPERTY()
	TObjectPtr<UAudioLibrary> SoundLibrary;
	
	float GlobalSFXVolume = 0.7f;	
	
};
