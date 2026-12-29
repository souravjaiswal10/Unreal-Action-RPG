// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "GASAttributeChangeTask.generated.h"

struct FOnAttributeChangeData;
class UAbilitySystemComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnAttributeChanged, FGameplayAttribute, Attribute, float, NewValue, float, OldValue);

/** Blueprint async task that broadcasts changes to one Ability System attribute. */
UCLASS(BlueprintType, meta = (ExposedAsyncProxy = AsyncTask))
class SWORDGAME_API UGASAttributeChangeTask : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()
	
public:
    UPROPERTY(BlueprintAssignable)
    FOnAttributeChanged OnAttributeChanged;

    /** Creates a task and subscribes to changes of the selected attribute. */
    UFUNCTION(BlueprintCallable, meta = (BlueprintInternalUseOnly = "true"))
    static UGASAttributeChangeTask* ListenForAttributeChange(UAbilitySystemComponent* AbilitySystemComponent, FGameplayAttribute Attribute);

    /** Removes the attribute listener and marks this async task for cleanup. */
    UFUNCTION(BlueprintCallable)
    void EndTask();

    TWeakObjectPtr<UAbilitySystemComponent> ASC;
    FGameplayAttribute AttributeToListenFor;

    /** Relays an attribute change through the Blueprint-assignable delegate. */
    void AttributeChanged(const FOnAttributeChangeData& Data);
};
