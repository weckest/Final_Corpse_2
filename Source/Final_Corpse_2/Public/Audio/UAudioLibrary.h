// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "UAudioLibrary.generated.h"

class USoundBase;
/**
 * 
 */
UCLASS()
class FINAL_CORPSE_2_API UAudioLibrary : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX")
	TMap<FName, TObjectPtr<USoundBase>> Sounds;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Music")
	TMap<FName, TObjectPtr<USoundBase>> Tracks;
};
