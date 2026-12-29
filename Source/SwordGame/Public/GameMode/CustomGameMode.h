// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "CustomGameMode.generated.h"

/**
 * Ends the match and coordinates shutdown of the server and connected clients.
 */
UCLASS()
class SWORDGAME_API ACustomGameMode : public AGameMode
{
	GENERATED_BODY()

public:
    /** Ends the match, asks remote clients to quit, then shuts down the host/server. */
    UFUNCTION(BlueprintCallable, Category = "GameMode")
    void HandleObjectiveComplete();

private:
    FTimerHandle ShutdownTimerHandle;

    /** Quits the game process or stops the dedicated server after the client delay. */
    void ShutdownServerOrHost();
};
