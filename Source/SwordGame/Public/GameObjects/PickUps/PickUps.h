// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PickUps.generated.h"

/** Base actor for collectible pickups spawned by gameplay events. */
UCLASS()
class SWORDGAME_API APickUps : public AActor
{
	GENERATED_BODY()
	
public:	
	/** Enables per-frame ticking for pickup subclasses. */
	APickUps();

protected:
	/** Initializes the pickup when it enters play. */
	virtual void BeginPlay() override;

public:	
	/** Updates the pickup each frame; subclasses can add behavior here. */
	virtual void Tick(float DeltaTime) override;

};
