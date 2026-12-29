// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"

#include "GASGameplayAbility.generated.h"

/**
 * Base gameplay ability that provides shared activation behavior and optional debug output.
 */
UCLASS()
class SWORDGAME_API UGASGameplayAbility : public UGameplayAbility {
	GENERATED_BODY()

public:
    /** Activates the ability and prints its name when ability debugging is enabled. */
    virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Sword|Debug")
    bool bDrawDebugs{false};
};
