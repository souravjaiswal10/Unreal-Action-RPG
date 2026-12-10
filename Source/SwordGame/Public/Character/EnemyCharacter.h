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
class UPawnSensingComponent;
class ATreasures;


/**
 *
 */
UCLASS()
class SWORDGAME_API AEnemyCharacter : public ABaseCharacter, public IHitInterface {
    GENERATED_BODY()

public:
    AEnemyCharacter();
    virtual void Tick(float DeltaTime) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
    virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
    virtual UAttributeSet* GetAttributeSet() const override;
    virtual void Destroyed() override;

    virtual void GetHit(const FVector& ImpactPoint) override;

    void DirectionalHitReact(const FVector& ImpactPoint);

    float GetAcceptanceRadius() { return AcceptanceRadius; }

    float GetMinAttackDelay() { return MinAttackDelay; }

    float GetMaxAttackDelay() { return MaxAttackDelay; }

    UFUNCTION(BlueprintImplementableEvent)
    float GetTimelineLength();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Replicated)
    bool bIsBeingLaunched{false};

    void StopMovementUntilLanded();

    FTimerHandle PatrolTimer{};

    void PatrolTimerFinished();
    void CheckPatrolTarget();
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
    virtual void BeginPlay() override;

    /**
     * Play montage functions
     */
    void PlayHitReactMontage(const FName& SectionName);

    virtual void HandleDeath() override;

    // Selecting Patrol Targets.
    bool InTargetRange(AActor* Target, double Radius);

    void MoveToTarget(AActor* Target);

    AActor* ChoosePatrolTarget();

private:

    UFUNCTION()
    void EnableMovementOnLanded(const FHitResult& Hit);

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent{};

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UPawnSensingComponent> PawnSensing{};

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

    UPROPERTY(EditAnywhere, Category = "Sword|Treasure")
    TArray<TSubclassOf<ATreasures>> TreasureClasses{};

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sword|AI", meta = (AllowPrivateAccess = "true"))
    float AcceptanceRadius{20.f};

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

    UFUNCTION()
    void PawnSeen(APawn* SeenPawn);
};
