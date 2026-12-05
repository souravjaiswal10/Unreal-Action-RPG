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

/**
 *
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class SWORDGAME_API UGASWidgetComponent : public UWidgetComponent {
    GENERATED_BODY()

public:
protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditAnywhere, Category = "Sword|AttributeMap")
    TMap<FGameplayAttribute, FGameplayAttribute> AttributeMap;

private:
    TWeakObjectPtr<ABaseCharacter> BaseCharacter{};
    TWeakObjectPtr<UCustomAbilitySystemComponent> AbilitySystemComponent{};
    TWeakObjectPtr<UGASAttributeSet> AttributeSet{};

    void InitAbilitySystemData();
    bool IsASCInitialized() const;
    void InitializeAttributeDelegate();
    void BindWidgetToAttributeChanges(UWidget* WidgetObject, const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair) const;

    UFUNCTION()
    void OnASCInitialized(UAbilitySystemComponent* ASC, UAttributeSet* AS);

    UFUNCTION()
    void BindToAttributeChanges();
};
