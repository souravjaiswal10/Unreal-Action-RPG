// Fill out your copyright notice in the Description page of Project Settings.

#include "Items/Item.h"

#include "Character/PlayerCharacter.h"
#include "Components/SphereComponent.h"
#include "NiagaraComponent.h"
#include "SwordGame/DebugMacros.h"

// Sets default values
AItem::AItem() {
    // Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = true;

    ItemMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ItemMeshComponent"));
    SetRootComponent(ItemMesh);

    ItemMesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
    ItemMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    Sphere = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere"));
    Sphere->SetupAttachment(GetRootComponent());

    EmbersEffect = CreateDefaultSubobject<UNiagaraComponent>(TEXT("Embers"));
    EmbersEffect->SetupAttachment(GetRootComponent());
}

void AItem::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
    const FHitResult& SweepResult) {
    const FString OtherActorName = OtherActor->GetName();
    //GEngine->AddOnScreenDebugMessage(1, 30.f, FColor::Red, OtherActorName);

    TObjectPtr<APlayerCharacter> PlayerCharacter{Cast<APlayerCharacter>(OtherActor)};
    if (PlayerCharacter) {
        PlayerCharacter->SetOverlappingItem(this);
    }
}

void AItem::OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex) {
    const FString OtherActorName = FString("Ending Overlap with: ") + OtherActor->GetName();
    if (GEngine) {
        //GEngine->AddOnScreenDebugMessage(1, 30.f, FColor::Blue, OtherActorName);
    }
    TObjectPtr<APlayerCharacter> PlayerCharacter = Cast<APlayerCharacter>(OtherActor);
    if (PlayerCharacter) {
        PlayerCharacter->SetOverlappingItem(nullptr);
    }
}

// Called when the game starts or when spawned
void AItem::BeginPlay() {
    Super::BeginPlay();

    if (GEngine) {
        GEngine->AddOnScreenDebugMessage(1, 2.f, FColor::Cyan, FString("Item OnScreen Message!"));
    }

    Sphere->OnComponentBeginOverlap.AddDynamic(this, &AItem::OnSphereOverlap);
    Sphere->OnComponentEndOverlap.AddDynamic(this, &AItem::OnSphereEndOverlap);
}

// Called every frame
void AItem::Tick(float DeltaTime) {
    Super::Tick(DeltaTime);
    // UE_LOG(LogTemp, Warning, TEXT("DeltaTime: %f"), DeltaTime);

    RunningTime += DeltaTime;

    if (ItemState == EItemState::EIS_Hovering) {
        AddActorWorldOffset(FVector(0.f, 0.f, TransformedSin()));
    }
}

float AItem::TransformedSin() {
    return Amplitude * FMath::Sin(RunningTime * TimeConstant);
}

float AItem::TransformedCos() {
    return Amplitude * FMath::Cos(RunningTime * TimeConstant);
}
