// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/GASGameplayAbility.h"
#include "TertiaryGameplayAbility.generated.h"


class AOrbitMovement;

/**
 * Player ability for spawning and managing the temporary orbiting axe attack.
 */
UCLASS()
class SWORDGAME_API UTertiaryGameplayAbility : public UGASGameplayAbility
{
	GENERATED_BODY()

public:
	/** Sets the ability's per-character instance and prediction policies. */
	UTertiaryGameplayAbility();

	 // Assign BP_OrbitingAxe in the Gameplay Ability Blueprint defaults
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Orbit|Axe")
    TSubclassOf<AOrbitMovement> OrbitingAxeClass{};

    // Socket on the character's mesh where the axe starts/returns
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Orbit|Axe")
    FName HandSocketName{FName("AxeSocket")};

    /** Spawns the configured axe at the hand socket and applies the tertiary effect. */
    UFUNCTION(BlueprintCallable, Category = "Orbit|Axe")
    void SpawnOrbitingAxe();
	
protected:
    /** Commits the ability cost and cooldown, ending the ability if the commit fails. */
    virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

    /** Restores the equipped weapon's visibility and clears the active orbiting axe. */
    virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

private:
    /** Sends the tertiary-attack completion event when the orbiting axe is destroyed. */
    UFUNCTION()
    void OnOrbitingAxeFinished(AActor* DestroyedActor);

    UPROPERTY(EditAnywhere, Category = "Effects")
    TSubclassOf<UGameplayEffect> TertiaryEffect{};
};
