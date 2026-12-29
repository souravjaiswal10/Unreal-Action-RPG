// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "BreakableActors.generated.h"


class UGeometryCollectionComponent;
class UCapsuleComponent;
class ATreasures;

/** Destructible Chaos actor that spawns one configured treasure when it breaks. */
UCLASS()
class SWORDGAME_API ABreakableActors : public AActor {
	GENERATED_BODY()

public:	
	/** Creates the geometry collection and pawn collision capsule. */
	ABreakableActors();

	/** Performs the actor tick; ticking is disabled by default. */
	virtual void Tick(float DeltaTime) override;

	/** Spawns a random configured treasure once when the actor is hit. */
	void OnHit(const FVector& ImpactPoint);

	/** Handles the Chaos break event, spawns treasure, and schedules actor removal. */
	UFUNCTION()
	void OnGeometryBreak(const FChaosBreakEvent& ChaosBreakEvent);

protected:
	/** Enables and binds Chaos break notifications at startup. */
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<UGeometryCollectionComponent> GeometryCollection{};

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
    TObjectPtr<UCapsuleComponent> CapsuleComponent{};

private:
    UPROPERTY(EditAnywhere, Category = "Breakable Properties")
    TArray<TSubclassOf<ATreasures>> TreasureClasses{};

	bool bIsBroken{false};
};
