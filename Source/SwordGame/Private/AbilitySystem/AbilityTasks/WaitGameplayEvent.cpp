// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/AbilityTasks/WaitGameplayEvent.h"

void UWaitGameplayEvent::StartActivatation() {
    Activate();
}

UWaitGameplayEvent* UWaitGameplayEvent::WaitGameplayEventToActorProxy(
    AActor* TargetActor, FGameplayTag EventTag, bool OnlyTriggerOnce, bool OnlyMatchExact) {
    UWaitGameplayEvent* MyObj = NewObject<UWaitGameplayEvent>();
    MyObj->SetAbilityActor(TargetActor);
    MyObj->Tag = EventTag;
    MyObj->OnlyTriggerOnce = OnlyTriggerOnce;
    MyObj->OnlyMatchExact = OnlyMatchExact;
    return MyObj;
}