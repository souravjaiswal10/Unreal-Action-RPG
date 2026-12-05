// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AbilitySystem/GASAttributeSet.h"
#include "GASAttributeWidget.generated.h"

/**
 * 
 */
UCLASS()
class SWORDGAME_API UGASAttributeWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sword|Attributes")
    FGameplayAttribute Attribute{};

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sword|Attributes")
    FGameplayAttribute MaxAttribute{};

    void OnAttributeChange(const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair, UGASAttributeSet* AttributeSet, float OldValue);
    bool MatchesAttributes(const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair) const;

    UFUNCTION(BlueprintImplementableEvent, meta = (DisplayName = "On Attribute Change"))
    void BP_OnAttributeChange(float NewValue, float NewMaxValue, float OldValue);

    UPROPERTY(BlueprintReadOnly, Category = "Sword|Attributes")
    TWeakObjectPtr<AActor> AvatarActor{};
};
