// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AbilitySystem/Abilities/GASGameplayAbility.h"
#include "CoreMinimal.h"

#include "HitReactAbility.generated.h"

/**
 * Captures hit direction data for the enemy hit-reaction ability.
 */
UCLASS()
class SWORDGAME_API UHitReactAbility : public UGASGameplayAbility {
    GENERATED_BODY()

public:
    /** Builds hit-reaction data from the impact location and attacker. */
    void GetHit(const FVector& ImpactPoint, AActor* Instigator);

    /** Stores the avatar-to-attacker direction and passes the hit to GetHit. */
    UFUNCTION(BlueprintCallable, Category = "Sword|Abilities")
    void CacheHitDirectionVectors(AActor* Instigator, const FVector& ImpactPoint);

    UPROPERTY(BlueprintReadOnly, Category = "Sword|Abilities")
    FVector AvatarForward;

    UPROPERTY(BlueprintReadOnly, Category = "Sword|Abilities")
    FVector ToInstigator;
};
