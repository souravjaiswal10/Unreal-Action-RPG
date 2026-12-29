// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AbilitySystem/GASAttributeSet.h"
#include "GASAttributeWidget.generated.h"

/** Widget base that displays a current attribute alongside its maximum value. */
UCLASS()
class SWORDGAME_API UGASAttributeWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sword|Attributes")
    FGameplayAttribute Attribute{};

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sword|Attributes")
    FGameplayAttribute MaxAttribute{};

    /** Reads the mapped values and forwards them to the Blueprint update event. */
    void OnAttributeChange(const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair, UGASAttributeSet* AttributeSet, float OldValue);

    /** Checks whether this widget is configured for the supplied attribute pair. */
    bool MatchesAttributes(const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair) const;

    /** Blueprint hook for updating the displayed current and maximum values. */
    UFUNCTION(BlueprintImplementableEvent, meta = (DisplayName = "On Attribute Change"))
    void BP_OnAttributeChange(float NewValue, float NewMaxValue, float OldValue);

    UPROPERTY(BlueprintReadOnly, Category = "Sword|Attributes")
    TWeakObjectPtr<AActor> AvatarActor{};
};
