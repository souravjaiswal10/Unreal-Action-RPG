// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/GASGameplayAbility.h"
#include "SearchForTargets.generated.h"


namespace EPathFollowingResult {
enum Type : int;
}
class AEnemyCharacter;
class AAIController;
class UWaitGameplayEvent;
class UAbilityTask_WaitDelay;
class ABaseCharacter;
class UAITask_MoveTo;

/**
 * Runs the enemy AI loop that finds a living player, approaches, and attacks.
 */
UCLASS()
class SWORDGAME_API USearchForTargets : public UGASGameplayAbility
{
	GENERATED_BODY()
	
public:
    /** Configures this AI ability to run once per enemy on the server. */
    USearchForTargets();

    /** Initializes the enemy/controller references and begins the search cycle. */
    virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

    /** Ends the target-search ability and its associated ability tasks. */
    virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

    TWeakObjectPtr<AEnemyCharacter> OwningEnemy{};
    TWeakObjectPtr<AAIController> OwningAIController{};
    TWeakObjectPtr<ABaseCharacter> TargetBaseCharacter{};

private:
    /** Waits for a randomized delay before searching for a player. */
    void StartSearch();

    /** Sends the enemy toward its living target and prepares to attack. */
    void MoveToTargetAndAttack();

    /** Finds the nearest living player and starts chasing or restarts the search. */
    UFUNCTION()
    void Search();

    /** Attempts to activate the enemy's tagged attack ability. */
    UFUNCTION()
    void Attack();

    /** Handles move completion and schedules an attack when the target is reached. */
    UFUNCTION()
    void AttackTarget(TEnumAsByte<EPathFollowingResult::Type> Result, AAIController* AIController);

    /** Restarts the search after an attack ends if the enemy is not being launched. */
    UFUNCTION()
    void EndAttackEventReceived(FGameplayEventData Payload);

    UPROPERTY()
    TObjectPtr<UWaitGameplayEvent> WaitGameplayEventTask{};

    UPROPERTY()
    TObjectPtr<UAbilityTask_WaitDelay> SearchDelayTask{};

    UPROPERTY()
    TObjectPtr<UAbilityTask_WaitDelay> AttackDelayTask{};

    UPROPERTY()
    TObjectPtr<UAITask_MoveTo> MoveToLocationOrActorTask{};
};
