// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InGameWidget.h"
#include "InGameWonWidget.generated.h"

/**
 * 
 */
UCLASS()
class JRBPONG_API UInGameWonWidget : public UInGameWidget
{
	GENERATED_BODY()

protected:

	virtual bool Initialize() override;

	UFUNCTION()
	void OnQuitClicked();

	UFUNCTION()
	void OnStartOverButtonClicked();

	UPROPERTY(meta = (BindWidget))
	class UButton* QuitButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* StartOverButton;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* WinNumberText;

public:
	UFUNCTION(BlueprintCallable)
	void UpdateWinText();
};
