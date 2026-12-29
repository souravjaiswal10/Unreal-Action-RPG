// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AbilitySystem/Abilities/GASGameplayAbility.h"
#include "CoreMinimal.h"
#include "PrimaryGameplayAbility.generated.h"

/**
 * Base for the player's primary attack, including a configurable weapon hit-box test.
 */
UCLASS()
class SWORDGAME_API UPrimaryGameplayAbility : public UGASGameplayAbility {
    GENERATED_BODY()

public:
    /** Traces the active weapon's swing and returns the actor at the impact point. */
    UFUNCTION(BlueprintCallable, Category = "Sword|Abilities|Primary|Overlap")
    TArray<AActor*> HitBoxOverlapTest(FGameplayEventData Payload);

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Sword|Abilities|Primary|Overlap")
    float HitBoxRadius{100.0f};

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Sword|Abilities|Primary|Overlap")
    float HitBoxForwardOffset{200.0f};

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Sword|Abilities|Primary|Overlap")
    float HitBoxElevationOffset{20.0f};
};
