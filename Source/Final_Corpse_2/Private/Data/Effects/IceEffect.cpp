// Fill out your copyright notice in the Description page of Project Settings.


#include "Data/Effects/IceEffect.h"

#include "TimerManager.h"
#include "Character/PlayerCharacter.h"
#include "Data/Effects/LifestealEffect.h"
#include "Enemies/BaseEnemy.h"
#include "Enemies/EnemyStatsComponent.h"
#include "Engine/Engine.h"
#include "GameFramework/CharacterMovementComponent.h"


void UIceEffect::OnAdded(AActor* Owner, int32 Count)
{
	Super::OnAdded(Owner, Count);
	if (!bIsAdded)
	{
		if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(Owner))
		{
			PlayerCharacter->GamePlayEvent.AddDynamic(this, &UIceEffect::Slow);
			PlayerCharacter->GamePlayEvent.AddDynamic(this, &UIceEffect::RemoveEnemy);
			bIsAdded = true;
			
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("Ice Added")));
			}
		}
	}
}

void UIceEffect::OnCountChanged(int32 NewCount)
{
	Super::OnCountChanged(NewCount);
}

void UIceEffect::OnRemoved(AActor* Owner)
{
	if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(Owner))
	{
		PlayerCharacter->GamePlayEvent.RemoveDynamic(this, &UIceEffect::Slow);
		PlayerCharacter->GamePlayEvent.RemoveDynamic(this, &UIceEffect::RemoveEnemy);
	}
	for (auto& Entry : SlowTimerHandles)
	{
		if (ABaseEnemy* Enemy = Entry.Key.Get())
		{
			Enemy->GetWorldTimerManager().ClearTimer(Entry.Value);
			RestoreEnemySpeed(Enemy);
		}
	}
	SlowTimerHandles.Empty();
	Super::OnRemoved(Owner);
}

void UIceEffect::Slow(const FGameplayEventData& GamePlayEventData)
{
	if (GamePlayEventData.EventTag != FGameplayTag::RequestGameplayTag(FName("Event.Enemy.Hit"))) return;
	
	if (ABaseEnemy* Enemy = Cast<ABaseEnemy>(GamePlayEventData.Target))
	{
		if (UEnemyStatsComponent* EnemyStats = Enemy->GetComponentByClass<UEnemyStatsComponent>())
		{
			if (UCharacterMovementComponent* EnemyMovement = Enemy->GetCharacterMovement())
			{
				const float SlowSpeed = EnemyStats->BaseMoveSpeed * (1.0f - FMath::Clamp(SlowAmount, 0.0f, 1.0f));
				EnemyMovement->MaxWalkSpeed = SlowSpeed;
				EnemyMovement->MaxWalkSpeedCrouched = SlowSpeed;
				FTimerHandle& TimerHandle = SlowTimerHandles.FindOrAdd(Enemy);
				Enemy->GetWorldTimerManager().SetTimer(TimerHandle, [this, Enemy]()
				{
					RestoreEnemySpeed(Enemy);
					SlowTimerHandles.Remove(Enemy);
				}, SlowTime * FMath::Max(EffectCount, 1), false);
			}
		}
	}
}

void UIceEffect::RemoveEnemy(const FGameplayEventData& GamePlayEventData)
{
	Super::RemoveEnemy(GamePlayEventData);
	if (GamePlayEventData.EventTag != FGameplayTag::RequestGameplayTag(FName("Event.Enemy.Killed"))) return;
	if (ABaseEnemy* Enemy = Cast<ABaseEnemy>(GamePlayEventData.Target))
	{
		if (FTimerHandle* TimerHandle = SlowTimerHandles.Find(Enemy))
		{
			Enemy->GetWorldTimerManager().ClearTimer(*TimerHandle);
			SlowTimerHandles.Remove(Enemy);
		}
	}
}

void UIceEffect::RestoreEnemySpeed(ABaseEnemy* Enemy)
{
	if (!IsValid(Enemy)) return;
	UEnemyStatsComponent* EnemyStats = Enemy->GetComponentByClass<UEnemyStatsComponent>();
	UCharacterMovementComponent* EnemyMovement = Enemy->GetCharacterMovement();
	if (!EnemyStats || !EnemyMovement) return;
	EnemyMovement->MaxWalkSpeed = EnemyStats->BaseMoveSpeed;
	EnemyMovement->MaxWalkSpeedCrouched = EnemyStats->BaseMoveSpeed;
}
