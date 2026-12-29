// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Items/Item.h"
#include "Treasures.generated.h"

/** Collectible item that adds treasure value and can unlock an ability. */
UCLASS()
class SWORDGAME_API ATreasures : public AItem {
    GENERATED_BODY()

public:
    /** Adds this pickup's value to the shared collected total and updates availability. */
    void AddTreasureValue();

    /** Returns whether collecting treasure has made an ability available. */
    UFUNCTION(BlueprintCallable, Category = "Treasure Properties")
    bool IsAbilityAvailable() const { return bAbilityAvailable; }

protected:
    /** Collects the treasure when a player enters the pickup radius. */
    virtual void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
        bool bFromSweep, const FHitResult& SweepResult);

private:
    UPROPERTY(EditAnywhere, Category = "Treasure Properties")
    int32 TreasureValue{};

    static int32 TotalTreasuresCollected;

    bool bAbilityAvailable{false};
};
