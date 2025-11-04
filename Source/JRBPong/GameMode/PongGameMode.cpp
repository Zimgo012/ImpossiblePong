// Fill out your copyright notice in the Description page of Project Settings.


#include "PongGameMode.h"
#include "../Widget/InGamePausedWidget.h"
#include "../Widget/InGameWonWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"
#include "../GameState/PongGameState.h"

APongGameMode::APongGameMode()
{
	GameStateClass = APongGameState::StaticClass();
}

void APongGameMode::BeginPlay()
{
	Super::BeginPlay();
	StartCountDown();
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
	
	APongGameState* GameState = Cast<APongGameState>(UGameplayStatics::GetGameState(World));
	if (!GameState) return;

	UGameplayStatics::SetGamePaused(World, true);
	PlayerController->bShowMouseCursor = true;
	PlayerController->SetInputMode(FInputModeUIOnly());

	if (bPlayerWon && WonWidget)
	{

		if (!WonWidgetInstance) 
		{
			WonWidgetInstance = CreateWidget<UInGameWonWidget>(PlayerController, WonWidget);
			if (WonWidgetInstance)
				WonWidgetInstance->AddToViewport();
		}
		WonWidgetInstance->UpdateWinText();
	}
	else if (!bPlayerWon && LostWidget)
	{
		LostWidgetInstance = CreateWidget<UInGameLostWidget>(PlayerController, LostWidget);
		if (LostWidgetInstance)
			LostWidgetInstance->AddToViewport();
	}
}

void APongGameMode::StartCountDown()
{
	UWorld* World = GetWorld();
	if (!World) return;

	
	UGameplayStatics::SetGamePaused(World, true);


	if (!CountdownWidgetInstance && CountdownWidget)
	{
		CountdownWidgetInstance = CreateWidget<UGameStartCounterWidget>(World, CountdownWidget);
		if (CountdownWidgetInstance)
			CountdownWidgetInstance->AddToViewport();
	}


	CountdownTexts = { TEXT("Ready"), TEXT("Get set"), TEXT("GO!") };
	CountdownIndex = 0;
	LastTickTime = FPlatformTime::Seconds();

	
	FTSTicker::GetCoreTicker().AddTicker(
		FTickerDelegate::CreateWeakLambda(this, [this](float DeltaTime)
		{
			double CurrentTime = FPlatformTime::Seconds();
			if (CurrentTime - LastTickTime >= 1.0)
			{
				HandleCountdownTick();
				LastTickTime = CurrentTime;
			}
			return CountdownIndex < CountdownTexts.Num(); 
		})
	);
}

void APongGameMode::HandleCountdownTick()
{
	if (!CountdownWidgetInstance || !CountdownWidgetInstance->Number)
		return;


	if (CountdownIndex < CountdownTexts.Num())
	{
		CountdownWidgetInstance->Number->SetText(FText::FromString(CountdownTexts[CountdownIndex]));
		CountdownIndex++;

		
		if (CountdownIndex == CountdownTexts.Num())
		{
			double GoStartTime = FPlatformTime::Seconds();

			FTSTicker::GetCoreTicker().AddTicker(
				FTickerDelegate::CreateWeakLambda(this, [this, GoStartTime](float DeltaTime)
				{
					if (FPlatformTime::Seconds() - GoStartTime >= 1.0)
					{
						if (CountdownWidgetInstance)
						{
							CountdownWidgetInstance->RemoveFromParent();
							CountdownWidgetInstance = nullptr;
						}
						UGameplayStatics::SetGamePaused(GetWorld(), false);
						return false; 
					}
					return true; 
				})
			);
		}
	}
}
