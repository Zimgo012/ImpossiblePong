// Fill out your copyright notice in the Description page of Project Settings.


#include "PongGameMode.h"
#include "InGamePausedWidget.h"
#include "InGameWonWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"

void APongGameMode::BeginPlay()
{
	Super::BeginPlay();
}

void APongGameMode::TogglePauseMenu()
{
	UWorld* World = GetWorld();
	if (!World) return;
	APlayerController* PlayerController = World->GetFirstPlayerController();
	if (!PlayerController) return;

	bool bIsPaused = UGameplayStatics::IsGamePaused(World);

	if (bIsPaused)
	{
		UGameplayStatics::SetGamePaused(World, false);

		if (PauseMenuWidgetInstance)
		{
			PauseMenuWidgetInstance->RemoveFromParent();
			PauseMenuWidgetInstance = nullptr;
		}

		PlayerController->bShowMouseCursor = false;
		PlayerController->SetInputMode(FInputModeGameOnly());
	} else
	{
		UGameplayStatics::SetGamePaused(World, true);

		if (PauseMenuWidget)
		{
			PauseMenuWidgetInstance = CreateWidget<UInGamePausedWidget>(PlayerController, PauseMenuWidget);
			if (PauseMenuWidgetInstance)
			{
				PauseMenuWidgetInstance->AddToViewport();
			}

			PlayerController->bShowMouseCursor = true;
			PlayerController->SetInputMode(FInputModeUIOnly());
		}
	}

	
}

void APongGameMode::HandleGameOver(bool bPlayerWon)
{
	UWorld* World = GetWorld();
	if (!World) return;
	APlayerController* PlayerController = World->GetFirstPlayerController();
	if (!PlayerController) return;

	UGameplayStatics::SetGamePaused(World, true);
	PlayerController->bShowMouseCursor = true;
	PlayerController->SetInputMode(FInputModeUIOnly());

	if (bPlayerWon && WonWidget)
	{
		WonWidgetInstance = CreateWidget<UInGameWonWidget>(PlayerController, WonWidget);
		if (WonWidgetInstance)
			WonWidgetInstance->AddToViewport();
	}
	// else if (!bPlayerWon && LostWidget)
	// {
	// 	LostWidgetInstance = CreateWidget<UInGameLostWidget>(PC, LostWidget);
	// 	if (LostWidgetInstance)
	// 		LostWidgetInstance->AddToViewport();
	// }
}
