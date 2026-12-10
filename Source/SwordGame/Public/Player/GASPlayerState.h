// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AbilitySystemInterface.h"
#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"

#include "GASPlayerState.generated.h"

class UAbilitySystemComponent;
class UAttributeSet;
class ATargetPoint;

/**
 *
 */
UCLASS()
class SWORDGAME_API AGASPlayerState : public APlayerState, public IAbilitySystemInterface {
    GENERATED_BODY()

public:
    AGASPlayerState();
    virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
    UAttributeSet* GetAttributeSet() const { return AttributeSet; }

private:
    UPROPERTY(VisibleAnywhere, Category = "Sword|GAS|Abilities")
    TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent{};

    UPROPERTY()
    TObjectPtr<UAttributeSet> AttributeSet{};
};
