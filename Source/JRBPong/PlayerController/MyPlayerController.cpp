// Fill out your copyright notice in the Description page of Project Settings.

#include "MyPlayerController.h"
#include "../Paddle/Paddle.h"
#include "../GameMode/PongGameMode.h"
#include "Kismet/GameplayStatics.h"

void AMyPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	InputComponent-> BindAxis("MoveVertical", this, &AMyPlayerController::MoveVertical);
	InputComponent-> BindAction("PauseGame", IE_Pressed, this, &AMyPlayerController::PauseGame);
}

void AMyPlayerController::MoveVertical(float Value)
{
	if (Value != 0.0f)
	{
		APaddle* Paddle = Cast<APaddle>(GetPawn());
		if (Paddle)
		{
			Paddle->AddMovementInput(FVector(Value, 0.f, 0.f));
		}
	}
}

void AMyPlayerController::PauseGame()
{
	APongGameMode* PongGameMode = Cast<APongGameMode>(UGameplayStatics::GetGameMode(this));
	if (PongGameMode)
	{
		PongGameMode->TogglePauseMenu();
	}
}
