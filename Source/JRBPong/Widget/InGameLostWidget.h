// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InGameLostWidget.generated.h"

/**
 * 
 */
UCLASS()
class JRBPONG_API UInGameLostWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	virtual bool Initialize() override;

	UFUNCTION()
	void OnQuitClicked();

	UFUNCTION()
	void OnStartOverButtonClicked();

	UPROPERTY(meta = (BindWidget))
	class UButton* QuitButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* StartOverButton;
};
