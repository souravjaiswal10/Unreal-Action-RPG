// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "BreakableActors.generated.h"


class UGeometryCollectionComponent;
class UCapsuleComponent;
class ATreasures;

UCLASS()
class SWORDGAME_API ABreakableActors : public AActor {
	GENERATED_BODY()

public:	
	// Sets default values for this actor's properties
	ABreakableActors();
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void OnHit(const FVector& ImpactPoint);

	UFUNCTION()
	void OnGeometryBreak(const FChaosBreakEvent& ChaosBreakEvent);

protected:
	// Called when the game starts or when spawned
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
