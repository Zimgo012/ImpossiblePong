// Fill out your copyright notice in the Description page of Project Settings.


#include "MainMenuGameMode.h"
#include "Blueprint/UserWidget.h"

void AMainMenuGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (PongMenuWidget)
	{
		PongMenuWidgetInstance = CreateWidget<UUserWidget>(GetWorld(), PongMenuWidget);

		if (PongMenuWidgetInstance)
		{
			PongMenuWidgetInstance->AddToViewport();

			APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
			if (PlayerController)
			{
				PlayerController->bShowMouseCursor = true;
				PlayerController->SetInputMode(FInputModeGameAndUI());
			}
		}
	}
}