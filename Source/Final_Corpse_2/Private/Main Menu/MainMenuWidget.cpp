// Fill out your copyright notice in the Description page of Project Settings.


#include "Main Menu/MainMenuWidget.h"

#include "Audio/MusicSubsystem.h"
#include "Audio/USFXSubsystem.h"
#include "Components/Button.h"
#include "Components/Slider.h"
#include "Components/WidgetSwitcher.h"
#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"

void UMainMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (PlayButton)
	{
		PlayButton->OnClicked.AddDynamic(this, &UMainMenuWidget::OnPlayClicked);
	}
	
	if (SettingsButton)
	{
		SettingsButton->OnClicked.AddDynamic(this, &UMainMenuWidget::OnSettingsClicked);
	}
	if (CreditsButton)
	{
		CreditsButton->OnClicked.AddDynamic(this, &UMainMenuWidget::OnCreditsClicked);
	}

	if (SettingsBackButton)
	{
		SettingsBackButton->OnClicked.AddDynamic(this, &UMainMenuWidget::OnBackClicked);
	}
	if (CreditsBackButton)
	{
		CreditsBackButton->OnClicked.AddDynamic(this, &UMainMenuWidget::OnBackClicked);
	}
		
	if (QuitButton)
	{
		QuitButton->OnClicked.AddDynamic(this, &UMainMenuWidget::OnQuitClicked);
	}
		
	if (MenuSwitcher && MainMenuPanel)
	{
		MenuSwitcher->SetActiveWidget(MainMenuPanel);
	}
	
	if (MusicSlider)
	{
		if (UMusicSubsystem* MusicSys = GetGameInstance()->GetSubsystem<UMusicSubsystem>())
		{
			MusicSlider->SetValue(MusicSys->GetMusicVolume());
		}
		MusicSlider->OnValueChanged.AddDynamic(this, &UMainMenuWidget::OnMusicChanged);
	}
	
	if (SFXSlider)
	{
		if (USFXSubsystem* SFXSys = GetGameInstance()->GetSubsystem<USFXSubsystem>())
		{
			SFXSlider->SetValue(SFXSys->GetGlobalSFXVolume());
		}
		SFXSlider->OnValueChanged.AddDynamic(this, &UMainMenuWidget::OnSFXChanged);
	}
	
}

void UMainMenuWidget::OnPlayClicked()
{
	if (APlayerController* PC = GetOwningPlayer())
	{
		FInputModeGameOnly InputMode;
		PC->SetInputMode(InputMode);
		PC->bShowMouseCursor = false;
	}
	
	if (UGameInstance* GI = GetGameInstance())
	{
		if (USFXSubsystem* SFXSys = GI->GetSubsystem<USFXSubsystem>())
		{
			SFXSys->PlaySFX2D(UIClickSFX);
		}
	}
	
	UGameplayStatics::OpenLevel(this, GameplayLevelName);
}

void UMainMenuWidget::OnSettingsClicked()
{
	if (MenuSwitcher && SettingsPanel)
	{
		MenuSwitcher->SetActiveWidget(SettingsPanel);
	}
	
	if (UGameInstance* GI = GetGameInstance())
	{
		if (USFXSubsystem* SFXSys = GI->GetSubsystem<USFXSubsystem>())
		{
			SFXSys->PlaySFX2D(UIClickSFX);
		}
	}
}

void UMainMenuWidget::OnCreditsClicked()
{
	if (MenuSwitcher && CreditsPanel)
	{
		MenuSwitcher->SetActiveWidget(CreditsPanel);
	}
	
	if (UGameInstance* GI = GetGameInstance())
	{
		if (USFXSubsystem* SFXSys = GI->GetSubsystem<USFXSubsystem>())
		{
			SFXSys->PlaySFX2D(UIClickSFX);
		}
	}
}

void UMainMenuWidget::OnBackClicked()
{
	if (MenuSwitcher && MainMenuPanel)
	{
		MenuSwitcher->SetActiveWidget(MainMenuPanel);
	}
	
	if (UGameInstance* GI = GetGameInstance())
	{
		if (USFXSubsystem* SFXSys = GI->GetSubsystem<USFXSubsystem>())
		{
			SFXSys->PlaySFX2D(UIClickSFX);
		}
	}
}

void UMainMenuWidget::OnQuitClicked()
{
	if (UGameInstance* GI = GetGameInstance())
	{
		if (USFXSubsystem* SFXSys = GI->GetSubsystem<USFXSubsystem>())
		{
			SFXSys->PlaySFX2D(UIClickSFX);
		}
	}
	
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(),EQuitPreference::Quit, false);
}

void UMainMenuWidget::OnMusicChanged(float Value)
{
	if (UMusicSubsystem* MusicSys = GetGameInstance()->GetSubsystem<UMusicSubsystem>())
	{
		MusicSys->SetMusicVolume(Value);
	}
}

void UMainMenuWidget::OnSFXChanged(float Value)
{
	if (USFXSubsystem* SFXSys = GetGameInstance()->GetSubsystem<USFXSubsystem>())
	{
		SFXSys->SetGlobalSFXVolume(Value);
	}
}
