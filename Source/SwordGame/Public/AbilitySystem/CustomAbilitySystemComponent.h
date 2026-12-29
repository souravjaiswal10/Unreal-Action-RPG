// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AbilitySystemComponent.h"
#include "CoreMinimal.h"
#include "CustomAbilitySystemComponent.generated.h"

/**
 * Ability system component that auto-activates tagged abilities and supports level changes.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class SWORDGAME_API UCustomAbilitySystemComponent : public UAbilitySystemComponent {
    GENERATED_BODY()
public:
    /** Checks newly granted abilities for the auto-activation tag. */
    virtual void OnGiveAbility(FGameplayAbilitySpec& AbilitySpec) override;

    /** Rechecks replicated abilities for the auto-activation tag on clients. */
    virtual void OnRep_ActivateAbilities() override;

    /** Sets the level of an existing ability on the authoritative instance. */
    UFUNCTION(BlueprintCallable, Category = "Sword|Abilities")
    void SetAbilityLevel(TSubclassOf<UGameplayAbility> AbilityClass, int32 Level);

    /** Adds levels to an existing ability on the authoritative instance. */
    UFUNCTION(BlueprintCallable, Category = "Sword|Abilities")
    void AddToAbilityLevel(TSubclassOf<UGameplayAbility> AbilityClass, int32 Level = 1);

private:
    /** Activates a granted ability when it carries the ActivateOnGiven asset tag. */
    void HandleAutoActivatedAbility(const FGameplayAbilitySpec& AbilitySpec);
};
