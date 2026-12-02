// Fill out your copyright notice in the Description page of Project Settings.


#include "Data/Effects/LifestealEffect.h"

#include "Abilities/PlayerStats.h"
#include "Character/PlayerCharacter.h"
#include "Engine/Engine.h"
#include "Engine/Player.h"
#include "GameFramework/Actor.h"

void ULifestealEffect::OnAdded(AActor* Player, int32 Count)
{
	Super::OnAdded(Player, Count);
	if (!bIsAdded)
	{
		if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(Player))
		{
			PlayerCharacter->GamePlayEvent.AddDynamic(this, &ULifestealEffect::Lifesteal);
			bIsAdded = true;
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Lifesteal Added")));
			}
		}
	}
}

void ULifestealEffect::OnCountChanged(int32 NewCount)
{
	Super::OnCountChanged(NewCount);
}

void ULifestealEffect::OnRemoved(AActor* Player)
{
	if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(Player))
	{
		PlayerCharacter->GamePlayEvent.RemoveDynamic(this, &ULifestealEffect::Lifesteal);
	}
	Super::OnRemoved(Player);
}

void ULifestealEffect::Lifesteal(const FGameplayEventData& GamePlayEventData)
{
	if (GamePlayEventData.EventTag != FGameplayTag::RequestGameplayTag(FName("Event.Enemy.Damaged"))) return;

	
	if (APlayerCharacter* Player = Cast<APlayerCharacter>(GamePlayEventData.Actor))
	{
		if (UPlayerStats* PlayerStats = Player->GetComponentByClass<UPlayerStats>())
		{
			float& Health = PlayerStats->GetMaxStatValue(FGameplayTag::RequestGameplayTag(FName("Stats.Health")));
			float& LifeSteal = PlayerStats->GetMaxStatValue(FGameplayTag::RequestGameplayTag(FName("Stats.LifeSteal")));
			
			float LifeToGain = GamePlayEventData.Magnitude * LifeSteal;
			
			PlayerStats->UpdateCurrentStatValue(FGameplayTag::RequestGameplayTag(FName("Stats.Health")), LifeToGain, EEditType::Add);
			
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Green, FString::Printf(TEXT("Health Gained: %f"), GamePlayEventData.Magnitude * LifeSteal));
			}
			
			Player->GamePlayEvent.Broadcast({FGameplayTag::RequestGameplayTag(FName("Event.Player.Healed")), this, nullptr, LifeToGain});
			//Update the UI?????
		}
	}
}
