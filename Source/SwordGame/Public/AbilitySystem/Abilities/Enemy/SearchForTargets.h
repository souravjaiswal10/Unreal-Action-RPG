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
 * 
 */
UCLASS()
class SWORDGAME_API USearchForTargets : public UGASGameplayAbility
{
	GENERATED_BODY()
	
public:
    USearchForTargets();
    virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
    virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

    TWeakObjectPtr<AEnemyCharacter> OwningEnemy{};
    TWeakObjectPtr<AAIController> OwningAIController{};
    TWeakObjectPtr<ABaseCharacter> TargetBaseCharacter{};

private:
    void StartSearch();
    void MoveToTargetAndAttack();

    UFUNCTION()
    void Search();

    UFUNCTION()
    void Attack();

    UFUNCTION()
    void AttackTarget(TEnumAsByte<EPathFollowingResult::Type> Result, AAIController* AIController);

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
