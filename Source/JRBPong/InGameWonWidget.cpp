// Fill out your copyright notice in the Description page of Project Settings.


#include "InGameWonWidget.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"


bool UInGameWonWidget::Initialize()
{
	if (!Super::Initialize()) return false;
	if (QuitButton)
		QuitButton->OnClicked.AddDynamic(this, &UInGameWonWidget::OnQuitClicked);
	if (StartOverButton)
		StartOverButton->OnClicked.AddDynamic(this, &UInGameWonWidget::OnStartOverButtonClicked);

	return true;
}


void UInGameWonWidget::OnQuitClicked()
{
	UGameplayStatics::OpenLevel(this, FName("MainMenuLevel"));
}

void UInGameWonWidget::OnStartOverButtonClicked()
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

	// Make sure game is unpaused first
	UGameplayStatics::SetGamePaused(GetWorld(), false);

	// Restore input mode and hide cursor
	if (PC)
	{
		PC->SetShowMouseCursor(false);
		PC->SetInputMode(FInputModeGameOnly());
	}

	// Remove the pause menu widget
	RemoveFromParent();

	// Reload the current level
	UGameplayStatics::OpenLevel(GetWorld(), FName("PongLevel"));
}