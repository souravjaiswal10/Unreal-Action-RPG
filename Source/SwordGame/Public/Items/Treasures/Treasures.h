// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Items/Item.h"
#include "Treasures.generated.h"

/**
 *
 */
UCLASS()
class SWORDGAME_API ATreasures : public AItem {
    GENERATED_BODY()

public:
    void AddTreasureValue();

    UFUNCTION(BlueprintCallable, Category = "Treasure Properties")
    bool IsAbilityAvailable() const { return bAbilityAvailable; }

protected:
    virtual void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
        bool bFromSweep, const FHitResult& SweepResult);

private:
    UPROPERTY(EditAnywhere, Category = "Treasure Properties")
    int32 TreasureValue{};

    static int32 TotalTreasuresCollected;

    bool bAbilityAvailable{false};
};
