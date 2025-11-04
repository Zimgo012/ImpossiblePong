// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PongMenuUI.generated.h"

/**
 * 
 */
UCLASS()
class JRBPONG_API UPongMenuUI : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual bool Initialize() override;

protected:

	UPROPERTY(meta = (BindWidget))
	class UButton* PlayButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* QuitButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* CreditsButton;

public:
	UFUNCTION()
	void OnPlayButtonClicked();

	UFUNCTION()
	void OnQuitButtonClicked();

	UFUNCTION()
	void OnCreditsButtonClicked();

	/** Animation Stuff Below Here*/
	
	
};
