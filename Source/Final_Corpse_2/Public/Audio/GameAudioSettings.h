// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "UObject/SoftObjectPtr.h"
#include "GameAudioSettings.generated.h"

class UAudioLibrary;
/**
 * 
 */
UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "AudioSystem"))
class FINAL_CORPSE_2_API UGameAudioSettings : public UDeveloperSettings
{
	GENERATED_BODY()
	
public:
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Audio")
	TSoftObjectPtr<UAudioLibrary> MasterAudioLibrary;
};
