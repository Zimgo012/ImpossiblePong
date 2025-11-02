// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MainMenuGameMode.generated.h"

/**
 * 
 */
UCLASS()
class JRBPONG_API AMainMenuGameMode : public AGameModeBase
{
	GENERATED_BODY()

	
public:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UUserWidget> PongMenuWidget;

protected:
	UPROPERTY()
	UUserWidget* PongMenuWidgetInstance;
	
	
};
