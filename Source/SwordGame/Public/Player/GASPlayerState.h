// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AbilitySystemInterface.h"
#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"

#include "GASPlayerState.generated.h"

class UAbilitySystemComponent;
class UAttributeSet;


/**
 *
 */
UCLASS()
class SWORDGAME_API AGASPlayerState : public APlayerState, public IAbilitySystemInterface {
    GENERATED_BODY()

public:
    AGASPlayerState();

    virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    // Deducts 1 soul on the server. Returns true if 0 souls remain (and ends the game).
    UFUNCTION(BlueprintCallable, Category = "Sword|Souls")
    bool DeductSoulOnDeath();

    UFUNCTION(BlueprintPure, Category = "Sword|Souls")
    int32 GetSouls() const { return Souls; }

    UAttributeSet* GetAttributeSet() const { return AttributeSet; }

protected:
    virtual void BeginPlay() override;

    UPROPERTY(ReplicatedUsing = OnRep_Souls, BlueprintReadOnly, Category = "Sword|Souls")
    int32 Souls;

    UFUNCTION()
    void OnRep_Souls();

private:
    UPROPERTY(VisibleAnywhere, Category = "Sword|GAS|Abilities")
    TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent{};

    UPROPERTY()
    TObjectPtr<UAttributeSet> AttributeSet{};
};
