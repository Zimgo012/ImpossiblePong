// Fill out your copyright notice in the Description page of Project Settings.

#include "MyPlayerController.h"
#include "Paddle.h"

void AMyPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	InputComponent-> BindAxis("MoveVertical", this, &AMyPlayerController::MoveVertical);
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
