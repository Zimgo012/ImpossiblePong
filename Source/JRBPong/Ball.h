// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Ball.generated.h"

UCLASS()
class JRBPONG_API ABall : public AActor
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	float CurrentBallSpeed = 5;

	UPROPERTY(EditAnywhere)
	float StartingBallSpeed = 5;

	UPROPERTY(EditAnywhere)
	float BallSpeedUpIncrement = 3;

	UPROPERTY(VisibleAnywhere)
	FVector BallDirection;

	FVector InitPos;

	
public:	
	// Sets default values for this actor's properties
	ABall();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	float RunningTime;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void MoveBall(float DeltaTime);
	
	UPROPERTY(EditAnywhere)
	class UStaticMeshComponent* BallMesh;
	
	UPROPERTY(EditAnywhere)
	class USphereComponent* BallCollision;
	
	UPROPERTY(EditAnywhere)
	int BounceToWin = 10;

	UPROPERTY(EditAnywhere)
	int TotalBounces = 0;

	UFUNCTION()
	void OnBallHit(UPrimitiveComponent* HitComp, AActor* OtherActor,
				   UPrimitiveComponent* OtherComp, FVector NormalImpulse,
				   const FHitResult& Hit);

	void ResetBall();

	UPROPERTY()
	bool bHasScored = false;
	
};	
