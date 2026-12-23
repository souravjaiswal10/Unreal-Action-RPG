// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Treasures/Treasures.h"

#include "Character/PlayerCharacter.h"

int32 ATreasures::TotalTreasuresCollected{0};
void ATreasures::AddTreasureValue() {
    TotalTreasuresCollected += TreasureValue;

    if (TotalTreasuresCollected >= 100) {
        TotalTreasuresCollected += TotalTreasuresCollected % 100;
        bAbilityAvailable = true;
    } else {
        bAbilityAvailable = false;
    }
}

void ATreasures::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult) {

    TObjectPtr<APlayerCharacter> PlayerCharacter{Cast<APlayerCharacter>(OtherActor)};
    if (IsValid(PlayerCharacter)) {
        AddTreasureValue();
        Destroy();
    }
}
