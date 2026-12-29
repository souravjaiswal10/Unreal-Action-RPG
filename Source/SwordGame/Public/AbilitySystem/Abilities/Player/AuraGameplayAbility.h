// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AbilitySystem/Abilities/GASGameplayAbility.h"
#include "CoreMinimal.h"
#include "AuraGameplayAbility.generated.h"

/**
 * Player aura ability with activation and completion hooks for Blueprint extension.
 */
UCLASS()
class SWORDGAME_API UAuraGameplayAbility : public UGASGameplayAbility {
    GENERATED_BODY()

public:
protected:
    /** Runs the base ability activation behavior when the aura starts. */
    virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

    /** Runs the base ability cleanup when the aura ends or is cancelled. */
    virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

private:
};
