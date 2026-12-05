// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/GASGameplayAbility.h"
#include "TertiaryGameplayAbility.generated.h"


class AOrbitMovement;

/**
 * 
 */
UCLASS()
class SWORDGAME_API UTertiaryGameplayAbility : public UGASGameplayAbility
{
	GENERATED_BODY()

public:
    UTertiaryGameplayAbility();

	 // Assign BP_OrbitingAxe in the Gameplay Ability Blueprint defaults
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Orbit|Axe")
    TSubclassOf<AOrbitMovement> OrbitingAxeClass{};

    // Socket on the character's mesh where the axe starts/returns
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Orbit|Axe")
    FName HandSocketName{FName("AxeSocket")};

    UFUNCTION(BlueprintCallable, Category = "Orbit|Axe")
    void SpawnOrbitingAxe();
	
protected:
    virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

    virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

private:
    UFUNCTION()
    void OnOrbitingAxeFinished(AActor* DestroyedActor);

    UPROPERTY(EditAnywhere, Category = "Effects")
    TSubclassOf<UGameplayEffect> TertiaryEffect{};
};
