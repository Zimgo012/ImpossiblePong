// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InGamePausedWidget.h"
#include  "InGameWonWidget.h"
#include "InGameLostWidget.h"
#include "GameFramework/GameMode.h"
#include "PongGameMode.generated.h"

/**
 * 
 */
UCLASS()
class JRBPONG_API APongGameMode : public AGameMode
{
	GENERATED_BODY()

public:
	APongGameMode();
	
	virtual void BeginPlay() override;

	UFUNCTION()
	void TogglePauseMenu();

	UFUNCTION()
	void HandleGameOver(bool bPlayerWon); 

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UInGamePausedWidget> PauseMenuWidget;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UInGameWonWidget> WonWidget;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UInGameLostWidget> LostWidget;

private:
	UPROPERTY()
	UInGamePausedWidget* PauseMenuWidgetInstance;

	UPROPERTY()
	UInGameWonWidget* WonWidgetInstance;

	UPROPERTY()
	UInGameLostWidget* LostWidgetInstance;
};
