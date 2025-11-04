// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameState.h"
#include "PongGameState.generated.h"

/**
 * 
 */
UCLASS()
class JRBPONG_API APongGameState : public AGameState
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	int PlayerScore;

	UFUNCTION()
	void AddScore(bool bPlayerScored);
};
