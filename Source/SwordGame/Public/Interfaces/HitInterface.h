// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "HitInterface.generated.h"

/** Reflection wrapper for the native hit-response interface. */
UINTERFACE(MinimalAPI)
class UHitInterface : public UInterface
{
	GENERATED_BODY()
};

/** Interface for actors that respond to a hit at a world-space impact point. */
class SWORDGAME_API IHitInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
    /** Handles a hit at the given impact point. */
    virtual void GetHit(const FVector& ImpactPoint) = 0;
};
