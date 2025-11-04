// Fill out your copyright notice in the Description page of Project Settings.


#include "InGameWonWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "../GameInstance/PongGameInstance.h"


bool UInGameWonWidget::Initialize()
{
	if (!Super::Initialize()) return false;
	if (QuitButton)
		QuitButton->OnClicked.AddDynamic(this, &UInGameWonWidget::OnQuitClicked);
	if (StartOverButton)
		StartOverButton->OnClicked.AddDynamic(this, &UInGameWonWidget::OnStartOverButtonClicked);

	UpdateWinText();
	return true;
}


void UInGameWonWidget::OnQuitClicked()
{
	UGameplayStatics::OpenLevel(this, FName("MainMenuLevel"));
}

void UInGameWonWidget::OnStartOverButtonClicked()
{
	// Unpause
	UGameplayStatics::SetGamePaused(GetWorld(), false);

	// Restore player input
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (PC)
	{
		PC->SetShowMouseCursor(false);
		PC->SetInputMode(FInputModeGameOnly());
	}

	RemoveFromParent();

	// Reload level
	UGameplayStatics::OpenLevel(GetWorld(), FName("PongLevel"));
}


void UInGameWonWidget::UpdateWinText()
{
	if (!WinNumberText) return;

	UPongGameInstance* GI = Cast<UPongGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	if (!GI) return;

	FString WinText = FString::Printf(TEXT("%d"), GI->PlayerWins);
	WinNumberText->SetText(FText::FromString(WinText));
}
