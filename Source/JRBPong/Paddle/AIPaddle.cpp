// Fill out your copyright notice in the Description page of Project Settings.

#include "AIPaddle.h"
#include "../Ball/Ball.h"
#include "GameFramework/Actor.h"
#include "Kismet/KismetMathLibrary.h"

void AAIPaddle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!TargetBall) return;

	// Determine current AI speed based on ball bounces
	float CurrentSpeed = MaxTrackingSpeed;

	if (TargetBall->TotalBounces >= BounceSlowdownThreshold)
	{
		float ExcessBounces = TargetBall->TotalBounces - BounceSlowdownThreshold;
		CurrentSpeed = FMath::Lerp(MaxTrackingSpeed, MinTrackingSpeed, FMath::Clamp(ExcessBounces / 10.f, 0.f, 1.f));
	}

	// Move towards the ball on X-axis only
	FVector PaddleLocation = GetActorLocation();
	FVector BallLocation = TargetBall->GetActorLocation();

	float Direction = FMath::Clamp(BallLocation.X - PaddleLocation.X, -1.f, 1.f);
	PaddleLocation.X += Direction * CurrentSpeed * DeltaTime;

	SetActorLocation(PaddleLocation, true);
}