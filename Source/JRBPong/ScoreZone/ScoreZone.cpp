// Fill out your copyright notice in the Description page of Project Settings.


#include "ScoreZone.h"
#include "../Paddle/Paddle.h"
#include "../GameMode/PongGameMode.h"
#include "../GameInstance/PongGameInstance.h"
#include "../Paddle/AIPaddle.h"
#include "../Paddle/PlayerPaddle.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"
#include "../Ball/Ball.h"

// Sets default values
AScoreZone::AScoreZone()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	ScoreZone = CreateDefaultSubobject<UBoxComponent>(TEXT("Score Zone"));
	ScoreZoneMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Score Zone Mesh"));
	
	RootComponent = ScoreZone;
	ScoreZone->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	ScoreZone->SetSimulatePhysics(false);
	ScoreZone->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ScoreZoneMesh->SetupAttachment(ScoreZone);

}

// Called when the game starts or when spawned
void AScoreZone::BeginPlay()
{
	Super::BeginPlay();

	ScoreZone->OnComponentBeginOverlap.AddDynamic(this, &AScoreZone::ScoreOverlapBegin);
	
}

// Called every frame
void AScoreZone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AScoreZone::ScoreOverlap(AActor* OtherActor)
{
	ABall* BallRef = Cast<ABall>(OtherActor);

	if (BallRef)
	{
		if (ScoringPaddle)
		{
			
			BallRef -> ResetBall();
		}
	}
}

void AScoreZone::ScoreOverlapBegin(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
)
{
	if (!OtherActor || OtherActor == this) return;
	ABall* BallRef = Cast<ABall>(OtherActor);
	if (!BallRef || BallRef->bHasScored) return;

	BallRef->bHasScored = true;  

	APongGameMode* GameMode = Cast<APongGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
	if (!GameMode) return;
	UPongGameInstance* GI = Cast<UPongGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	if (!GI) return;

	if (Cast<APlayerPaddle>(ScoringPaddle))
	{
		GI->AddWin();   
		GameMode->HandleGameOver(true);  // Player wins
		
	}
	else if (Cast<AAIPaddle>(ScoringPaddle))
	{
		GameMode->HandleGameOver(false); // Player loses
	}
	

	// ScoreOverlap(OtherActor);
}

