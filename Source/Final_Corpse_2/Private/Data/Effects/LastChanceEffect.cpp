// Fill out your copyright notice in the Description page of Project Settings.


#include "Data/Effects/LastChanceEffect.h"

#include "Character/PlayerCharacter.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerState.h"

void ULastChanceEffect::OnAdded(AActor* Owner, int32 Count)
{
	Super::OnAdded(Owner, Count);
	if (!bIsAdded)
	{
		if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(Owner))
		{
			PlayerCharacter->GamePlayEvent.AddDynamic(this, &ULastChanceEffect::LastChance);
			bIsAdded = true;
			
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Last Chance Added")));
			}
		}
	}
}

void ULastChanceEffect::OnCountChanged(int32 NewCount)
{
	Super::OnCountChanged(NewCount);
}

void ULastChanceEffect::OnRemoved(AActor* Owner)
{
	if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(Owner))
	{
		PlayerCharacter->GamePlayEvent.RemoveDynamic(this, &ULastChanceEffect::LastChance);
	}
	Super::OnRemoved(Owner);
}

void ULastChanceEffect::LastChance(const FGameplayEventData& EventData)
{
	if (EventData.EventTag != FGameplayTag::RequestGameplayTag(FName("Event.Player.Damaged"))) return;
	
	if (APlayerCharacter* Player = Cast<APlayerCharacter>(EventData.Actor))
	{
		if (UPlayerStats* PlayerStats = Player->GetComponentByClass<UPlayerStats>())
		{
			float& CurrentHealth = PlayerStats->GetCurrentStatValue(FGameplayTag::RequestGameplayTag(FName("Stats.Health")));
			float& MaxHealth = PlayerStats->GetMaxStatValue(FGameplayTag::RequestGameplayTag(FName("Stats.Health")));
			if (CurrentHealth / MaxHealth <= 0.25)
			{
				//gain 35% max health
				float HealthToGain = MaxHealth * 0.35f;
				
				if (GEngine)
				{
					GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Last Chance Healing: %.2f"), HealthToGain));
				}
				
				PlayerStats->UpdateCurrentStatValue(FGameplayTag::RequestGameplayTag(FName("Stats.Health")), HealthToGain, EEditType::Add);
				Player->GamePlayEvent.Broadcast({FGameplayTag::RequestGameplayTag(FName("Event.Player.Healed")), Player, nullptr, HealthToGain});
			}
		}
	}	
}
