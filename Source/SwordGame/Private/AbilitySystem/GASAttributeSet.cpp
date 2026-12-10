// Fill out your copyright notice in the Description page of Project Settings.

#include "AbilitySystem/GASAttributeSet.h"

#include "GameplayEffectExtension.h"
#include "Net/UnrealNetwork.h"

void UGASAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const {
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, Health, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, MaxHealth, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, Mana, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, MaxMana, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, Treasure, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, MaxTreasure, COND_None, REPNOTIFY_Always);

    DOREPLIFETIME(ThisClass, bAttributesInitialized);
}

void UGASAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) {
    Super::PostGameplayEffectExecute(Data);

    if (!bAttributesInitialized) {
        bAttributesInitialized = true;
        OnAttributesInitialized.Broadcast();
    }
}

void UGASAttributeSet::OnRep_AttributesInitialized() {
    if (!bAttributesInitialized) {
        bAttributesInitialized = true;
        OnAttributesInitialized.Broadcast();
    }
}

void UGASAttributeSet::OnRep_Health(const FGameplayAttributeData& OldValue) {
    GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, Health, OldValue);
}

void UGASAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldValue) {
    GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, MaxHealth, OldValue);
}

void UGASAttributeSet::OnRep_Mana(const FGameplayAttributeData& OldValue) {
    GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, Mana, OldValue);
}

void UGASAttributeSet::OnRep_MaxMana(const FGameplayAttributeData& OldValue) {
    GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, MaxMana, OldValue);
}

void UGASAttributeSet::OnRep_Treasure(const FGameplayAttributeData& OldValue) {
    GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, Treasure, OldValue);
}

void UGASAttributeSet::OnRep_MaxTreasure(const FGameplayAttributeData& OldValue) {
    GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, MaxTreasure, OldValue);
}
