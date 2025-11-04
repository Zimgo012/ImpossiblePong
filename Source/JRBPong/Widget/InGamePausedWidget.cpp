#include "InGamePausedWidget.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

bool UInGamePausedWidget::Initialize()
{
	if (!Super::Initialize()) return false;

	if (ResumeButton)
		ResumeButton->OnClicked.AddDynamic(this, &UInGamePausedWidget::OnResumeClicked);
	if (QuitButton)
		QuitButton->OnClicked.AddDynamic(this, &UInGamePausedWidget::OnQuitClicked);
	if (StartOverButton)
		StartOverButton->OnClicked.AddDynamic(this, &UInGamePausedWidget::OnStartOverButtonClicked);

	return true;
}

void UInGamePausedWidget::OnResumeClicked()
{
	UGameplayStatics::SetGamePaused(GetWorld(), false);
	RemoveFromParent();

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	PC->SetShowMouseCursor(false);
	PC->SetInputMode(FInputModeGameOnly());
}

void UInGamePausedWidget::OnQuitClicked()
{
	UGameplayStatics::OpenLevel(this, FName("MainMenuLevel"));
}

void UInGamePausedWidget::OnStartOverButtonClicked()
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
