// Fill out your copyright notice in the Description page of Project Settings.


#include "PongGameMode.h"
#include "InGamePausedWidget.h"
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
