// Fill out your copyright notice in the Description page of Project Settings.

#include "GameObjects/Breakable/BreakableActors.h"

#include "Components/CapsuleComponent.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "Items/Treasures/Treasures.h"

// Sets default values
ABreakableActors::ABreakableActors() {
    // Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = false;

    GeometryCollection = CreateDefaultSubobject<UGeometryCollectionComponent>(TEXT("GeometryCollection"));
    SetRootComponent(GeometryCollection);
    GeometryCollection->SetGenerateOverlapEvents(true);
    GeometryCollection->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera, ECollisionResponse::ECR_Ignore);
    GeometryCollection->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Ignore);

    CapsuleComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
    CapsuleComponent->SetupAttachment(GetRootComponent());
    CapsuleComponent->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
    CapsuleComponent->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Block);
}

// Called when the game starts or when spawned
void ABreakableActors::BeginPlay() {
    Super::BeginPlay();

    if (GeometryCollection) {
        // Bind to the break event if you need to handle geometry break
        // GeometryCollection provides OnChaosBreakEvent delegate
        GeometryCollection->SetNotifyBreaks(true);
        GeometryCollection->SetNotifyGlobalCollision(true);
        GeometryCollection->OnChaosBreakEvent.AddDynamic(this, &ABreakableActors::OnGeometryBreak);
    }
}

// Called every frame
void ABreakableActors::Tick(float DeltaTime) {
    Super::Tick(DeltaTime);
}

void ABreakableActors::OnHit(const FVector& ImpactPoint) {
    if (bIsBroken) {
        return;
    }
    bIsBroken = true;
    TObjectPtr<UWorld> World{GetWorld()};
    if (IsValid(World) && TreasureClasses.Num() > 0) {
        FVector Location{GetActorLocation()};
        Location.Z += 75.f;
        const int32 Selection{ FMath::RandRange(0, TreasureClasses.Num() - 1) };
        World->SpawnActor<ATreasures>(TreasureClasses[Selection], Location, GetActorRotation());
    }
}

void ABreakableActors::OnGeometryBreak(const FChaosBreakEvent& ChaosBreakEvent) {
    // Handle geometry collection break event here
    // This is called when the geometry collection breaks
    OnHit(GetActorLocation());
    SetLifeSpan(2.f);

    // Disable the capsule component for pawn collision after breaking.
    if (CapsuleComponent) {
        CapsuleComponent->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Ignore);
    }
}
