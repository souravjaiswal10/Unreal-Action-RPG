// Fill out your copyright notice in the Description page of Project Settings.


#include "Utils/OrbitMovement.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/RotatingMovementComponent.h"

// Sets default values
AOrbitMovement::AOrbitMovement()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
    // Replicate actor transform to clients in multiplayer
    bReplicates = true;
    SetReplicateMovement(true);

    // 1. Root component handles the orbital position in world space
    RootSphere = CreateDefaultSubobject<USphereComponent>(TEXT("RootSphere"));
    SetRootComponent(RootSphere);
    RootSphere->InitSphereRadius(20.f);
    RootSphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    // 2. Mesh component is a child so it can spin independently on its own axis
    AxeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("AxeMesh"));
    AxeMesh->SetupAttachment(RootComponent);
    AxeMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    // 3. RotatingMovement spins ONLY the AxeMesh, not the RootSphere
    SelfRotatingMovement = CreateDefaultSubobject<URotatingMovementComponent>(TEXT("SelfRotatingMovement"));
    SelfRotatingMovement->bRotationInLocalSpace = true;
}

// Called when the game starts or when spawned
void AOrbitMovement::BeginPlay()
{
	Super::BeginPlay();
    // Configure the self-spin component to rotate the child mesh
    SelfRotatingMovement->SetUpdatedComponent(AxeMesh);
    SelfRotatingMovement->RotationRate = SelfSpinRate;

    // Start the orbit in front of the owner based on their current facing direction
    if (AActor* OwnerActor = GetOwner()) {
        CurrentAngle = OwnerActor->GetActorRotation().Yaw;
    }
}

// Called every frame
void AOrbitMovement::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
    // Run orbital position updates on the server (clients receive smooth updates via ReplicateMovement)
    if (!HasAuthority())
        return;

    AActor* OwnerActor = GetOwner();
    if (!OwnerActor) {
        Destroy();
        return;
    }

    // 1. Advance the revolution angle
    float DeltaAngle = OrbitSpeed * DeltaTime;
    CurrentAngle = FMath::Fmod(CurrentAngle + DeltaAngle, 360.f);
    AccumulatedDegrees += FMath::Abs(DeltaAngle);

    // 2. Convert degrees to radians and calculate the circular offset
    float AngleRad = FMath::DegreesToRadians(CurrentAngle);
    FVector OrbitOffset;
    OrbitOffset.X = FMath::Cos(AngleRad) * OrbitRadius;
    OrbitOffset.Y = FMath::Sin(AngleRad) * OrbitRadius;
    OrbitOffset.Z = HeightOffset;

    // 3. Move the axe around the owner's current location (even if the player moves!)
    FVector NewLocation = OwnerActor->GetActorLocation() + OrbitOffset;
    SetActorLocation(NewLocation);

    // 4. Destroy once the full revolution is complete (we will hook the "return to hand" logic here later)
    if (AccumulatedDegrees >= TotalOrbitDegrees) {
        Destroy();
    }
}

