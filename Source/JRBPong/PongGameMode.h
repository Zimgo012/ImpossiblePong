// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InGamePausedWidget.h"
#include  "InGameWonWidget.h"
#include "GameFramework/GameModeBase.h"
#include "PongGameMode.generated.h"

/**
 * 
 */
UCLASS()
class JRBPONG_API APongGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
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

	//Lose widget here
	// UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	// TSubclassOf<UInGameLos> WonWidget2;

private:
	UPROPERTY()
	UInGamePausedWidget* PauseMenuWidgetInstance;

	UPROPERTY()
	UInGameWonWidget* WonWidgetInstance;

	// UPROPERTY()
	
};
