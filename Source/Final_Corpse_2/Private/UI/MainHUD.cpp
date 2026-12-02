// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/MainHUD.h"

#include "TimerManager.h"
#include "Abilities/PlayerStats.h"
#include "Character/PlayerCharacter.h"
#include "Components/HorizontalBox.h"
#include "Components/InventoryComponent.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Engine/Engine.h"
#include "GameFramework/Pawn.h"
#include "UI/Widgets/ItemSlotWidget.h"

void UMainHUD::NativeConstruct()
{
	Super::NativeConstruct();
	
	RefreshAll();
	
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimerForNextTick(
			FTimerDelegate::CreateUObject(this,&UMainHUD::RefreshAll));
	}
}

void UMainHUD::HandleGoldScoreEvent(const FGameplayEventData& GameplayEventData)
{
	static const FGameplayTag MoneyTag = FGameplayTag::RequestGameplayTag(FName("Event.Player.MoneyChanged"));
	static const FGameplayTag ScoreTag = FGameplayTag::RequestGameplayTag(FName("Event.Player.ScoreChanged"));
	
	if (GameplayEventData.EventTag == MoneyTag || GameplayEventData.EventTag == ScoreTag)
	{
		RefreshGoldandScore();
	}
}

void UMainHUD::RefreshGoldandScore()
{
	if (GoldText && PlayerStats)
	{
		static const FGameplayTag MoneyTag = FGameplayTag::RequestGameplayTag(FName("Stats.Money"));
		const float* CurrentMoney = PlayerStats->CurrentStats.Find(MoneyTag);
		if (CurrentMoney)
		{
			GoldText->SetText(FText::FromString(FString::Printf(TEXT("Gold: %.0f"), CurrentMoney ? *CurrentMoney : 0.0f)));
		}
	}
	
	if (ScoreText)
	{
		const APlayerCharacter* Character = Cast<APlayerCharacter>(GetOwningPlayerPawn());
		ScoreText->SetText(FText::FromString(FString::Printf(TEXT("Score: %d"), Character ? Character->GetScore() : 0)));
	}
}

void UMainHUD::UpdatePrimaryAbility(const FGameplayEventData& GameplayEventData)
{
	if (GameplayEventData.EventTag != FGameplayTag::RequestGameplayTag(FName("Event.Player.Ability.Primary.Ready"))) return;
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Green, TEXT("Primary Ready"));
	}
}

void UMainHUD::UpdateSecondaryAbility(const FGameplayEventData& GameplayEventData)
{
	if (GameplayEventData.EventTag != FGameplayTag::RequestGameplayTag(FName("Event.Player.Ability.Secondary.Ready"))) return;
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Green, TEXT("Secondary Ready"));
	}
}

void UMainHUD::HandleHealthEvent(const FGameplayEventData& GameplayEventData)
{
	static const FGameplayTag HitTag = FGameplayTag::RequestGameplayTag(FName("Event.Player.Hit"));
	static const FGameplayTag HealedTag = FGameplayTag::RequestGameplayTag(FName("Event.Player.Healed"));
	
	if (GameplayEventData.EventTag == HitTag || GameplayEventData.EventTag == HealedTag)
	{
		RefreshHealth();
	}
}

void UMainHUD::RefreshHealth()
{
	UE_LOG(LogTemp, Warning, TEXT("HUD RefreshHealth Called. Stats = %d Bar = %d"), PlayerStats != nullptr, HealthBar != nullptr);
	if (!PlayerStats || !HealthBar) return;
	
	static const FGameplayTag healthTag = FGameplayTag::RequestGameplayTag(FName("Stats.Health"));
	const float* Current = PlayerStats->CurrentStats.Find(healthTag);
	const float* Max = PlayerStats->MaxStats.Find(healthTag);
	
	if (!Current || !Max || *Max <= 0.f) return;
	
	HealthBar->SetPercent(*Current / *Max);
	
	if (HealthText)
	{
		HealthText->SetText(FText::FromString(FString::Printf(TEXT("%.0f / %.0f"), *Current, *Max)));
	}
}

void UMainHUD::RefreshItemBar()
{
	UE_LOG(LogTemp, Warning, TEXT("HUD RefreshItemBar Called. Inventory = %d Itembar = %d ItemSlotClass = %d"), InventoryComponent != nullptr, Itembar != nullptr, ItemSlotClass != nullptr);
	if (!InventoryComponent || !Itembar || !ItemSlotClass) return;
	
	Itembar->ClearChildren();
	
	for (const auto& Pair : InventoryComponent->GetItems())
	{
		if (UItemSlotWidget* ItemSlot = CreateWidget<UItemSlotWidget>(this, ItemSlotClass))
		{
			ItemSlot->SetItem(Pair.Key, Pair.Value);
			Itembar->AddChild(ItemSlot);
		}
	}
}

void UMainHUD::TryBindToPlayer()
{
	if (bBoundToPlayer) return;
	
	APlayerController* PC = GetOwningPlayer();
	APawn* Pawn = PC ? PC->GetPawn() : nullptr;
	if (!Pawn) return;
	
	InventoryComponent = Pawn->FindComponentByClass<UInventoryComponent>();
	PlayerStats = Pawn->FindComponentByClass<UPlayerStats>();
	
	if (APlayerCharacter* Character = Cast<APlayerCharacter>(Pawn))
	{

		Character->GamePlayEvent.AddDynamic(this, &UMainHUD::HandleHealthEvent);
		Character->GamePlayEvent.AddDynamic(this, &UMainHUD::HandleGoldScoreEvent);
		
		if (PlayerStats)
		{
			PlayerStats->OnPlayerStatsUpdated.AddDynamic(this, &UMainHUD::HandleStatChanged);
		}
		if (InventoryComponent)
		{
			InventoryComponent->OnInventoryUpdated.AddDynamic(this, &UMainHUD::RefreshItemBar);
		}
		bBoundToPlayer = true;
	}
}

void UMainHUD::RefreshAll()
{
	TryBindToPlayer();
	RefreshHealth();
	RefreshItemBar();
	RefreshGoldandScore();
}

void UMainHUD::HandleStatChanged(FGameplayTag StatTag)
{
	static const FGameplayTag healthTag = FGameplayTag::RequestGameplayTag(FName("Stats.Health"));
	if (StatTag == healthTag)
	{
		RefreshHealth();
	}
}
