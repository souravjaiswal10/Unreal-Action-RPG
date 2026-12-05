// Fill out your copyright notice in the Description page of Project Settings.


#include "Tasks/GASAttributeChangeTask.h"

#include "AbilitySystemComponent.h"

UGASAttributeChangeTask* UGASAttributeChangeTask::ListenForAttributeChange(UAbilitySystemComponent* AbilitySystemComponent, FGameplayAttribute Attribute) {
    UGASAttributeChangeTask* WaitForAttributeChangeTask = NewObject<UGASAttributeChangeTask>();
    WaitForAttributeChangeTask->ASC = AbilitySystemComponent;
    WaitForAttributeChangeTask->AttributeToListenFor = Attribute;

    if (!IsValid(AbilitySystemComponent)) {
        WaitForAttributeChangeTask->RemoveFromRoot();
        return nullptr;
    }

    AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(Attribute).AddUObject(
        WaitForAttributeChangeTask, &UGASAttributeChangeTask::AttributeChanged);

    return WaitForAttributeChangeTask;
}

void UGASAttributeChangeTask::EndTask() {
    if (ASC.IsValid()) {
        ASC->GetGameplayAttributeValueChangeDelegate(AttributeToListenFor).RemoveAll(this);
    }

    SetReadyToDestroy();
    MarkAsGarbage();
}

void UGASAttributeChangeTask::AttributeChanged(const FOnAttributeChangeData& Data) {
    OnAttributeChanged.Broadcast(Data.Attribute, Data.NewValue, Data.OldValue);
}