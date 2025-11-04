// Fill out your copyright notice in the Description page of Project Settings.


#include "CreditsGameMode.h"
#include "../Widget/PongMenuUI.h"


void ACreditsGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (CreditsWidgetClass)
	{
		CreditsWidgetInstance = CreateWidget<UUserWidget>(GetWorld(), CreditsWidgetClass);

		if (CreditsWidgetInstance)
		{
			CreditsWidgetInstance->AddToViewport();

			APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
			if (PlayerController)
			{
				PlayerController->bShowMouseCursor = true;
				PlayerController->SetInputMode(FInputModeGameAndUI());
			}
		}
	}
}

