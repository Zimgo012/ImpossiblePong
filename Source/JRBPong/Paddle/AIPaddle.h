// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Paddle.h"
#include "AIPaddle.generated.h"

/**
 * 
 */
UCLASS()
class JRBPONG_API AAIPaddle : public APaddle
{

GENERATED_BODY()
	
public:

	// Override Tick
	virtual void Tick(float DeltaTime) override;

	// Reference to the ball
	UPROPERTY(EditAnywhere)
	class ABall* TargetBall;

	UPROPERTY(EditAnywhere)
	float MaxTrackingSpeed = 800.f;

	UPROPERTY(EditAnywhere)
	float MinTrackingSpeed = 200.f;

	UPROPERTY(EditAnywhere)
	float BounceSlowdownThreshold = 25; // AI starts to slow after this many bounces
};
