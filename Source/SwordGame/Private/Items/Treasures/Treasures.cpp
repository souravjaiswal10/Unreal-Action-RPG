// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Treasures/Treasures.h"

#include "Character/PlayerCharacter.h"

void ATreasures::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult) {

    TObjectPtr<APlayerCharacter> PlayerCharacter{Cast<APlayerCharacter>(OtherActor)};
    if (IsValid(PlayerCharacter)) {
        Destroy();
    }
}
