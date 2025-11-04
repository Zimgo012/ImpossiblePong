// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "CreditsGameMode.generated.h"

/**
 * 
 */
UCLASS()
class JRBPONG_API ACreditsGameMode : public AGameMode
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="UI")
	TSubclassOf<UUserWidget> CreditsWidgetClass;

protected:
	UPROPERTY()
	UUserWidget* CreditsWidgetInstance;
	
	
};


