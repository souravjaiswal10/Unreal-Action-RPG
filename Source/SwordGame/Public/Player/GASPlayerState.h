// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AbilitySystemInterface.h"
#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"

#include "GASPlayerState.generated.h"

class UAbilitySystemComponent;
class UAttributeSet;


/** Owns the player's replicated Ability System, attributes, and shared soul count. */
UCLASS()
class SWORDGAME_API AGASPlayerState : public APlayerState, public IAbilitySystemInterface {
    GENERATED_BODY()

public:
    /** Creates replicated ability and attribute components and initializes souls. */
    AGASPlayerState();

    /** Returns the player's Ability System Component. */
    virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

    /** Registers the soul count for network replication. */
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    // Deducts 1 soul on the server. Returns true if 0 souls remain (and ends the game).
    UFUNCTION(BlueprintCallable, Category = "Sword|Souls")
    bool DeductSoulOnDeath();

    /** Returns the current number of remaining souls. */
    UFUNCTION(BlueprintPure, Category = "Sword|Souls")
    int32 GetSouls() const { return Souls; }

    /** Returns the player's attribute set. */
    UAttributeSet* GetAttributeSet() const { return AttributeSet; }

protected:
    /** Runs base PlayerState startup behavior. */
    virtual void BeginPlay() override;

    UPROPERTY(ReplicatedUsing = OnRep_Souls, BlueprintReadOnly, Category = "Sword|Souls")
    int32 Souls;

    /** Logs the remaining soul count when the replicated value changes. */
    UFUNCTION()
    void OnRep_Souls();

private:
    UPROPERTY(VisibleAnywhere, Category = "Sword|GAS|Abilities")
    TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent{};

    UPROPERTY()
    TObjectPtr<UAttributeSet> AttributeSet{};
};
