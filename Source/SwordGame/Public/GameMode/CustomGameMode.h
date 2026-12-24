// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "CustomGameMode.generated.h"

/**
 * 
 */
UCLASS()
class SWORDGAME_API ACustomGameMode : public AGameMode
{
	GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "GameMode")
    void HandleObjectiveComplete();

private:
    FTimerHandle ShutdownTimerHandle;

    void ShutdownServerOrHost();
};
