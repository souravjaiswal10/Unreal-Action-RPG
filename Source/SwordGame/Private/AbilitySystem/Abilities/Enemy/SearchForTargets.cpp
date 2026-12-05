// Fill out your copyright notice in the Description page of Project Settings.

#include "AbilitySystem/Abilities/Enemy/SearchForTargets.h"

#include "AIController.h"
#include "Abilities/Async/AbilityAsync_WaitGameplayEvent.h"
#include "Abilities/Tasks/AbilityTask_WaitDelay.h"
#include "AbilitySystem/AbilityTasks/WaitGameplayEvent.h"
#include "AbilitySystemComponent.h"
#include "Character/EnemyCharacter.h"
#include "GameplayTags/Tags.h"
#include "Tasks/AITask_MoveTo.h"
#include "Utils/GASBlueprintFunctionLibrary.h"

USearchForTargets::USearchForTargets() {
    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
    NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;
}

void USearchForTargets::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
    const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) {
    Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

    OwningEnemy = Cast<AEnemyCharacter>(GetAvatarActorFromActorInfo());
    check(OwningEnemy.IsValid());
    OwningAIController = Cast<AAIController>(OwningEnemy->GetController());
    check(OwningAIController.IsValid());

    StartSearch();

    WaitGameplayEventTask = UWaitGameplayEvent::WaitGameplayEventToActorProxy(GetAvatarActorFromActorInfo(), Tags::Events::Enemy::AttackEnd);
    WaitGameplayEventTask->EventReceived.AddDynamic(this, &ThisClass::EndAttackEventReceived);
    WaitGameplayEventTask->StartActivatation();
}

void USearchForTargets::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
    const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) {
    Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void USearchForTargets::StartSearch() {
    if (bDrawDebugs)
        GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, FString::Printf(TEXT("USearchForTargets::StartSearch")));
    if (!OwningEnemy.IsValid())
        return;

    const float SearchDelay{FMath::RandRange(OwningEnemy->GetMinAttackDelay(), OwningEnemy->GetMaxAttackDelay())};
    SearchDelayTask = UAbilityTask_WaitDelay::WaitDelay(this, SearchDelay);
    SearchDelayTask->OnFinish.AddDynamic(this, &ThisClass::Search);
    SearchDelayTask->Activate();
}

void USearchForTargets::Search() {
    const FVector SearchOrigin{GetAvatarActorFromActorInfo()->GetActorLocation()};
    if (!OwningEnemy.IsValid())
        return;
    FClosestActorWithTagResult ClosestActorResult{UGASBlueprintFunctionLibrary::FindClosestActorWithTag(
        GetAvatarActorFromActorInfo(), SearchOrigin, SwordCharacterTags::Player, OwningEnemy->SearchRange)};

    TargetBaseCharacter = Cast<ABaseCharacter>(ClosestActorResult.Actor);

    if (!TargetBaseCharacter.IsValid()) {
        StartSearch();
        return;
    }
    if (TargetBaseCharacter->IsAlive()) {
        MoveToTargetAndAttack();
    } else {
        StartSearch();
    }
}

void USearchForTargets::MoveToTargetAndAttack() {
    if (!OwningEnemy.IsValid() || !OwningAIController.IsValid() || !TargetBaseCharacter.IsValid())
        return;
    if (!OwningEnemy->IsAlive()) {
        StartSearch();
        return;
    }

    MoveToLocationOrActorTask = UAITask_MoveTo::AIMoveTo(OwningAIController.Get(), FVector(), TargetBaseCharacter.Get(), OwningEnemy->GetAcceptanceRadius());

    MoveToLocationOrActorTask->OnMoveTaskFinished.AddUObject(this, &ThisClass::AttackTarget);
    MoveToLocationOrActorTask->ConditionalPerformMove();
}

void USearchForTargets::Attack() {
    const FGameplayTag AttackTag{Tags::Abilities::Enemy::Attack};
    GetAbilitySystemComponentFromActorInfo()->TryActivateAbilitiesByTag(AttackTag.GetSingleTagContainer());
}

void USearchForTargets::AttackTarget(TEnumAsByte<EPathFollowingResult::Type> Result, AAIController* AIController) {
    if (Result != EPathFollowingResult::Success) {
        StartSearch();
        return;
    }
    OwningEnemy->RotateToTarget(TargetBaseCharacter.Get());

    AttackDelayTask = UAbilityTask_WaitDelay::WaitDelay(this, OwningEnemy->GetTimelineLength());
    AttackDelayTask->OnFinish.AddDynamic(this, &ThisClass::Attack);
    AttackDelayTask->Activate();
}

void USearchForTargets::EndAttackEventReceived(FGameplayEventData Payload) {
    if (OwningEnemy.IsValid() && !OwningEnemy->bIsBeingLaunched) {
        StartSearch();
    }
}