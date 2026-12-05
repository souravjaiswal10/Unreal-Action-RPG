// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AbilitySystem/Abilities/GASGameplayAbility.h"
#include "CoreMinimal.h"

#include "HitReactAbility.generated.h"

/**
 *
 */
UCLASS()
class SWORDGAME_API UHitReactAbility : public UGASGameplayAbility {
    GENERATED_BODY()

public:
    void GetHit(const FVector& ImpactPoint, AActor* Instigator);

    UFUNCTION(BlueprintCallable, Category = "Sword|Abilities")
    void CacheHitDirectionVectors(AActor* Instigator, const FVector& ImpactPoint);

    UPROPERTY(BlueprintReadOnly, Category = "Sword|Abilities")
    FVector AvatarForward;

    UPROPERTY(BlueprintReadOnly, Category = "Sword|Abilities")
    FVector ToInstigator;
};
