// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CreditsWidget.generated.h"

/**
 * 
 */
UCLASS()
class JRBPONG_API UCreditsWidget : public UUserWidget
{
	GENERATED_BODY()

	virtual bool Initialize() override;

	UFUNCTION()
	void OnQuitButtonClick();

	UPROPERTY(meta = (BindWidget))
	class UButton* QuitButton;
};
