// Fill out your copyright notice in the Description page of Project Settings.


#include "Ball.h"
#include "Components/SphereComponent.h"
#include "Paddle.h"

#include "Components/BoxComponent.h"

// Sets default values
ABall::ABall()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	BallCollision = CreateDefaultSubobject<USphereComponent>(TEXT("Ball Collision"));
	BallMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ball Mesh"));

	BallCollision -> SetSimulatePhysics(true);
	BallCollision -> SetCollisionProfileName("Actor");
	BallCollision -> SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	BallCollision->SetCollisionProfileName(TEXT("BlockAllDynamic"));


	RootComponent = BallCollision;
	BallMesh->SetupAttachment(BallCollision);

	
}

// Called when the game starts or when spawned
void ABall::BeginPlay()
{
	Super::BeginPlay();

	CurrentBallSpeed = StartingBallSpeed;
	BallDirection = FVector(0.f, -1.f, 0.f);

	BallCollision -> OnComponentHit.AddDynamic(this, &ABall::OnBallHit);

	InitPos = GetActorLocation();
	
}

// Called every frame
void ABall::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	MoveBall(DeltaTime);
}

void ABall::MoveBall(float DeltaTime)
{
	FVector NewLocation = GetActorLocation() + (BallDirection * CurrentBallSpeed * DeltaTime);
	SetActorLocation(NewLocation, true);

	// ---- ROTATION LOGIC ----
	// Ensure you have a mesh component called BallMesh (or whatever your visible mesh is)
	if (!BallMesh) return;

	// Normalize movement direction
	FVector MovementDir = BallDirection.GetSafeNormal(0.0001f);
	if (MovementDir.IsNearlyZero()) return;

	// Compute angular rotation from linear movement
	float Radius = BallCollision->GetScaledSphereRadius();
	float Circumference = 2 * PI * Radius;

	// Convert traveled distance to rotation in degrees
	float RotationAngle = (CurrentBallSpeed * DeltaTime / Circumference) * 360.f;

	// Create rotation delta: pitch and roll depend on direction
	// (Negative pitch to make rotation match forward roll)
	FRotator RotationDelta(MovementDir.Y * -RotationAngle, 0.f, MovementDir.X * RotationAngle);

	// Apply rotation to the visible mesh
	BallMesh->AddLocalRotation(RotationDelta);
}

void ABall::OnBallHit(UPrimitiveComponent* HitComp, AActor* OtherActor,
					  UPrimitiveComponent* OtherComp, FVector NormalImpulse,
					  const FHitResult& Hit)
{
	if (!OtherActor || OtherActor == this)
		return;

	// Slight speed increase on each bounce
	CurrentBallSpeed += BallSpeedUpIncrement;

	// --- Paddle Bounce Logic ---
	if (APaddle* Paddle = Cast<APaddle>(OtherActor))
	{
		// Get paddle center
		FVector PaddleLocation = Paddle->GetActorLocation();

		// Compute offset relative to paddle width (X-axis)
		float HitOffset = GetActorLocation().X - PaddleLocation.X;

		// Paddle half-width (adjust depending on your mesh)
		float PaddleHalfWidth = Paddle->GetSimpleCollisionCylinderExtent().X;
		float NormalizedHit = FMath::Clamp(HitOffset / PaddleHalfWidth, -1.f, 1.f);

		// Define how steep the angle can get
		const float MaxBounceAngle = 60.f;
		float BounceAngle = NormalizedHit * MaxBounceAngle;

		// Convert to radians
		float Radians = FMath::DegreesToRadians(BounceAngle);

		// --- Determine which direction is "forward" ---
		// Assuming the paddle faces +Y (ball comes from +Y toward -Y)
		// If your paddle faces X instead, swap X <-> Y in next 2 lines
		BallDirection.X = FMath::Sin(Radians);
		BallDirection.Y = (BallDirection.Y > 0) ? -FMath::Cos(Radians) : FMath::Cos(Radians);

		BallDirection = BallDirection.GetSafeNormal();
		CurrentBallSpeed += BallSpeedUpIncrement;
		TotalBounces++;
		if (GEngine)
		{
			FString currentSpeed = FString::Printf(TEXT("CurrentBallSpeed: %.2f"), CurrentBallSpeed);
			GEngine->AddOnScreenDebugMessage(2, 10.f, FColor::Red, currentSpeed);
		}
	}
	else
	{
		// --- Wall Bounce Logic ---
		BallDirection = FMath::GetReflectionVector(BallDirection, Hit.ImpactNormal);
		BallDirection = BallDirection.GetSafeNormal();

		// Optional: add slight randomness to avoid getting stuck
		BallDirection.X += FMath::FRandRange(-0.05f, 0.05f);
		BallDirection = BallDirection.GetSafeNormal();
	}

	UE_LOG(LogTemp, Warning, TEXT("Hit %s | Normal: %s | NewDir: %s"),
		*OtherActor->GetName(),
		*Hit.ImpactNormal.ToString(),
		*BallDirection.ToString());
}

void ABall::ResetBall()
{

	SetActorLocation(InitPos);
	CurrentBallSpeed = StartingBallSpeed;
	TotalBounces = 0;

	
}


