// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Async/AbilityAsync_WaitGameplayEvent.h"
#include "WaitGameplayEvent.generated.h"

/**
 * Async gameplay-event listener with a Blueprint-callable factory and activation helper.
 */
UCLASS()
class SWORDGAME_API UWaitGameplayEvent : public UAbilityAsync_WaitGameplayEvent
{
	GENERATED_BODY()
	
public:
    /** Creates a listener for the specified gameplay tag on the target actor. */
    UFUNCTION(BlueprintCallable, Category = "Ability|Async", meta = (DefaultToSelf = "TargetActor", BlueprintInternalUseOnly = "TRUE"))
    static UWaitGameplayEvent* WaitGameplayEventToActorProxy(AActor* TargetActor,
        UPARAM(meta = (GameplayTagFilter = "GameplayEventTagsCategory")) FGameplayTag EventTag, bool OnlyTriggerOnce = false, bool OnlyMatchExact = true);

    /** Starts listening for the event configured by the factory. */
    void StartActivatation();
};
