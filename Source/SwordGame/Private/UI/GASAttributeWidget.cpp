// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/GASAttributeWidget.h"

void UGASAttributeWidget::OnAttributeChange(const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair, UGASAttributeSet* AttributeSet, float OldValue) {
    const float AttributeValue{Pair.Key.GetNumericValue(AttributeSet)};
    const float MaxAttributeValue{Pair.Value.GetNumericValue(AttributeSet)};

    BP_OnAttributeChange(AttributeValue, MaxAttributeValue, OldValue);
}

bool UGASAttributeWidget::MatchesAttributes(const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair) const {
    return Attribute == Pair.Key && MaxAttribute == Pair.Value;
}