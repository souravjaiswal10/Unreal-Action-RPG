// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AttributeSet.h"
#include "Components/WidgetComponent.h"
#include "CoreMinimal.h"
#include "GASWidgetComponent.generated.h"

class UAbilitySystemComponent;
class UGASAttributeSet;
class UCustomAbilitySystemComponent;
class ABaseCharacter;

/** Binds matching attribute widgets to a character's Ability System attribute changes. */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class SWORDGAME_API UGASWidgetComponent : public UWidgetComponent {
    GENERATED_BODY()

public:
protected:
    /** Finds the owning character and subscribes the widget tree to attribute updates. */
    virtual void BeginPlay() override;

    UPROPERTY(EditAnywhere, Category = "Sword|AttributeMap")
    TMap<FGameplayAttribute, FGameplayAttribute> AttributeMap;

private:
    TWeakObjectPtr<ABaseCharacter> BaseCharacter{};
    TWeakObjectPtr<UCustomAbilitySystemComponent> AbilitySystemComponent{};
    TWeakObjectPtr<UGASAttributeSet> AttributeSet{};

    /** Caches the owning character, Ability System, and attribute set. */
    void InitAbilitySystemData();

    /** Checks whether both Ability System and attribute data are available. */
    bool IsASCInitialized() const;

    /** Waits for attribute initialization or binds immediately when ready. */
    void InitializeAttributeDelegate();

    /** Binds a matching attribute widget to its current and maximum value updates. */
    void BindWidgetToAttributeChanges(UWidget* WidgetObject, const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair) const;

    /** Caches Ability System references when the owning character initializes them. */
    UFUNCTION()
    void OnASCInitialized(UAbilitySystemComponent* ASC, UAttributeSet* AS);

    /** Walks the widget tree and binds each configured attribute pair. */
    UFUNCTION()
    void BindToAttributeChanges();
};
