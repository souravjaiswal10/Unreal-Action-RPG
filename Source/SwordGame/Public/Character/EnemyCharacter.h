// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Character/BaseCharacter.h"
#include "Character/CharacterStates.h"
#include "CoreMinimal.h"
#include "Interfaces/HitInterface.h"
#include "EnemyCharacter.generated.h"

class UAbilitySystemComponent;
class UAnimMontage;
class UAttributeSet;
class AAIController;
class AWeapon;
class APickUps;


/**
 * AI-controlled combatant with its own Ability System, patrol behavior, and weapon.
 */
UCLASS()
class SWORDGAME_API AEnemyCharacter : public ABaseCharacter, public IHitInterface {
    GENERATED_BODY()

public:
    /** Creates the enemy's replicated Ability System and movement defaults. */
    AEnemyCharacter();

    /** Updates enemy behavior each frame. */
    virtual void Tick(float DeltaTime) override;

    /** Registers replicated enemy state. */
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    /** Returns the enemy's Ability System Component. */
    virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

    /** Returns the enemy's gameplay attribute set. */
    virtual UAttributeSet* GetAttributeSet() const override;

    /** Destroys the enemy's equipped weapon along with the character. */
    virtual void Destroyed() override;

    /** Handles a hit at the given world-space impact point. */
    virtual void GetHit(const FVector& ImpactPoint) override;

    /** Determines which side of the enemy was hit. */
    void DirectionalHitReact(const FVector& ImpactPoint);

    /** Returns the AI acceptance radius used when approaching a target. */
    float GetAcceptanceRadius() { return AcceptanceRadius; }

    /** Returns the lower bound for randomized attack delay. */
    float GetMinAttackDelay() { return MinAttackDelay; }

    /** Returns the upper bound for randomized attack delay. */
    float GetMaxAttackDelay() { return MaxAttackDelay; }

    /** Blueprint hook that supplies the duration of the enemy attack timeline. */
    UFUNCTION(BlueprintImplementableEvent)
    float GetTimelineLength();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Replicated)
    bool bIsBeingLaunched{false};

    /** Stops AI movement until the enemy lands after a launch. */
    void StopMovementUntilLanded();

    FTimerHandle PatrolTimer{};

    /** Resumes movement toward the current patrol target after a wait. */
    void PatrolTimerFinished();

    /** Selects a new patrol target when the current one is reached. */
    void CheckPatrolTarget();

    /** Updates chase, attack, or return-to-patrol behavior for the combat target. */
    void CheckCombatTarget();

    UPROPERTY(BlueprintReadOnly, Category = "Sword|Enemy|Combat")
    AActor* CombatTarget{};

    UPROPERTY(EditAnywhere, Category = "AI Navigation")
    float WaitMin{2.f};

    UPROPERTY(EditAnywhere, Category = "AI Navigation")
    float WaitMax{6.f};

    EEnemyState EnemyState{EEnemyState::EES_Patrolling};

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    EDeathPose DeathPose{EDeathPose::EDP_Alive};

protected:
    /** Initializes the enemy's Ability System, attributes, weapon, and patrol movement. */
    virtual void BeginPlay() override;

    /** Plays the configured hit-reaction montage section. */
    void PlayHitReactMontage(const FName& SectionName);

    /** Stops the enemy and spawns a configured pickup on death. */
    virtual void HandleDeath() override;

    /** Tests whether an actor is within the supplied distance. */
    bool InTargetRange(AActor* Target, double Radius);

    /** Requests AI movement toward the specified actor. */
    void MoveToTarget(AActor* Target);

    /** Chooses a patrol point other than the current target. */
    AActor* ChoosePatrolTarget();

private:
    /** Clears the launched state and resumes enemy attack-search events after landing. */
    UFUNCTION()
    void EnableMovementOnLanded(const FHitResult& Hit);

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent{};

    /**
     * Animation montages
     */
    UPROPERTY(EditDefaultsOnly, Category = "Montages")
    TObjectPtr<UAnimMontage> HitReactMontage{};

    /**
     * Navigation
     */

    UPROPERTY(EditAnywhere, Category = "AIController")
    TObjectPtr<AAIController> EnemyController{};

    UPROPERTY()
    TObjectPtr<UAttributeSet> AttributeSet{};

    UPROPERTY(EditAnywhere)
    TSubclassOf<AWeapon> WeaponClass{};

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sword|Weapons", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<AWeapon> EquippedWeapon{};

    UPROPERTY(EditAnywhere, Category = "Sword|Collectables")
    TArray<TSubclassOf<APickUps>> PickUpClasses{};

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sword|AI", meta = (AllowPrivateAccess = "true"))
    float AcceptanceRadius{40.f};

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sword|AI", meta = (AllowPrivateAccess = "true"))
    float MinAttackDelay{.1f};

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sword|AI", meta = (AllowPrivateAccess = "true"))
    float MaxAttackDelay{.5f};

    // Current patrol target
    UPROPERTY(EditInstanceOnly, Category = "AINavigation", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<AActor> PatrolTarget{};

    UPROPERTY(EditInstanceOnly, Category = "AINavigation", meta = (AllowPrivateAccess = "true"))
    TArray<AActor*> PatrolTargets{};

    UPROPERTY(EditAnywhere)
    double PatrolRadius{200.f};

    UPROPERTY(EditAnywhere)
    double AttackRadius = 150.f;
};
