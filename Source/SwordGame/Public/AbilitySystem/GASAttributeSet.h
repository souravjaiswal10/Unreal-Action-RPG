// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "GASAttributeSet.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FAttributesInitialized);

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName)                                                                                                           \
    GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName)                                                                                                 \
    GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName)                                                                                                               \
    GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName)                                                                                                               \
    GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

/**
 * Replicated health, mana, and treasure attributes used by Gameplay Ability System effects.
 */
UCLASS()
class SWORDGAME_API UGASAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
	
public:
    /** Registers the attributes and initialization state for network replication. */
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    /** Broadcasts the initialization event after the first Gameplay Effect executes. */
    virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

    UPROPERTY(BlueprintAssignable)
    FAttributesInitialized OnAttributesInitialized;

    UPROPERTY(ReplicatedUsing = OnRep_AttributesInitialized)
    bool bAttributesInitialized{false};

    /** Ensures the initialized flag is set and broadcasts its initialization event. */
    UFUNCTION()
    void OnRep_AttributesInitialized();

    UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Health)
    FGameplayAttributeData Health;

    UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxHealth)
    FGameplayAttributeData MaxHealth;

    UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Mana)
    FGameplayAttributeData Mana;

    UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxMana)
    FGameplayAttributeData MaxMana;

    UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Treasure)
    FGameplayAttributeData Treasure;

    UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxTreasure)
    FGameplayAttributeData MaxTreasure;

    /** Notifies the Ability System when replicated health changes. */
    UFUNCTION()
    void OnRep_Health(const FGameplayAttributeData& OldValue);

    /** Notifies the Ability System when replicated maximum health changes. */
    UFUNCTION()
    void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);

    /** Notifies the Ability System when replicated mana changes. */
    UFUNCTION()
    void OnRep_Mana(const FGameplayAttributeData& OldValue);

    /** Notifies the Ability System when replicated maximum mana changes. */
    UFUNCTION()
    void OnRep_MaxMana(const FGameplayAttributeData& OldValue);

    /** Notifies the Ability System when replicated treasure changes. */
    UFUNCTION()
    void OnRep_Treasure(const FGameplayAttributeData& OldValue);

    /** Notifies the Ability System when replicated maximum treasure changes. */
    UFUNCTION()
    void OnRep_MaxTreasure(const FGameplayAttributeData& OldValue);

    ATTRIBUTE_ACCESSORS(ThisClass, Health);
    ATTRIBUTE_ACCESSORS(ThisClass, MaxHealth);
    ATTRIBUTE_ACCESSORS(ThisClass, Mana);
    ATTRIBUTE_ACCESSORS(ThisClass, MaxMana);
    ATTRIBUTE_ACCESSORS(ThisClass, Treasure);
    ATTRIBUTE_ACCESSORS(ThisClass, MaxTreasure);
};
