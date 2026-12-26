// Fill out your copyright notice in the Description page of Project Settings.

#include "Player/GASPlayerState.h"

#include "AbilitySystem/CustomAbilitySystemComponent.h"
#include "AbilitySystem/GASAttributeSet.h"

#include "GameMode/CustomGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"

AGASPlayerState::AGASPlayerState() {
    SetNetUpdateFrequency(100.f);
    AbilitySystemComponent = CreateDefaultSubobject<UCustomAbilitySystemComponent>("AbilitySystemComponent");
    AbilitySystemComponent->SetIsReplicated(true);
    AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

    AttributeSet = CreateDefaultSubobject<UGASAttributeSet>("AttributeSet");
    Souls = 5;
}

UAbilitySystemComponent* AGASPlayerState::GetAbilitySystemComponent() const {
    return AbilitySystemComponent;
}

void AGASPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const {
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    // Replicates Souls from server to all connected clients
    DOREPLIFETIME(AGASPlayerState, Souls);
}

bool AGASPlayerState::DeductSoulOnDeath() {
    if (!HasAuthority()) {
        return false;
    }

    Souls = FMath::Max(0, Souls - 1);

    // Run RepNotify on the listen-server host as well
    OnRep_Souls();

    if (Souls <= 0) {
        if (TObjectPtr<ACustomGameMode> GameMode{GetWorld()->GetAuthGameMode<ACustomGameMode>()}) {
            GameMode->HandleObjectiveComplete();
        }
        return true; // All souls exhausted -> Game ending
    }

    return false; // Souls remaining -> Respawn
}

void AGASPlayerState::BeginPlay() {
    Super::BeginPlay();

    if (HasAuthority()) {
    }
}

void AGASPlayerState::OnRep_Souls() {
    UE_LOG(LogTemp, Log, TEXT("%s Souls remaining: %d"), *GetPlayerName(), Souls);
}
