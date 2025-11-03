// Fill out your copyright notice in the Description page of Project Settings.


#include "InGameLostWidget.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

bool UInGameLostWidget::Initialize()
{
	if (!Super::Initialize()) return false;
	if (QuitButton)
		QuitButton->OnClicked.AddDynamic(this, &UInGameLostWidget::OnQuitClicked);
	if (StartOverButton)
		StartOverButton->OnClicked.AddDynamic(this, &UInGameLostWidget::OnStartOverButtonClicked);

	return true;
}

void UInGameLostWidget::OnQuitClicked()
{
	UGameplayStatics::OpenLevel(this, FName("MainMenuLevel"));
}

void UInGameLostWidget::OnStartOverButtonClicked()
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