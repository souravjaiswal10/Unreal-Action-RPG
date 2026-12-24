// Fill out your copyright notice in the Description page of Project Settings.

#include "GameMode/CustomGameMode.h"

#include "Kismet/KismetSystemLibrary.h"
#include "Player/CustomPlayerController.h"
#include "TimerManager.h"

void ACustomGameMode::HandleObjectiveComplete() {
    if (!HasAuthority() || HasMatchEnded()) {
        return;
    }

    // 1. Lock in match end so duplicate triggers are ignored
    EndMatch();

    // 2. Tell every remote client to close their game first
    for (FConstPlayerControllerIterator It{GetWorld()->GetPlayerControllerIterator()}; It; ++It) {
        if (TObjectPtr<ACustomPlayerController> PC{Cast<ACustomPlayerController>(It->Get())}) {
            if (!PC->IsLocalController()) {
                PC->Client_QuitSession();
            }
        }
    }

    // 3. Give remote clients 0.5s to receive the Reliable RPC before closing the host/server
    if (!GetWorldTimerManager().IsTimerActive(ShutdownTimerHandle)) {
        GetWorldTimerManager().SetTimer(ShutdownTimerHandle, this, &ACustomGameMode::ShutdownServerOrHost, 0.5f, false);
    }
}

void ACustomGameMode::ShutdownServerOrHost() {
    if (IsRunningDedicatedServer()) {
        // Headless dedicated server has no local PlayerController
        FGenericPlatformMisc::RequestExit(false);
        return;
    }

    // Closes the entire app in Development/Shipping builds, and stops PIE in Editor
    UKismetSystemLibrary::QuitGame(GetWorld(), GetWorld()->GetFirstPlayerController(), EQuitPreference::Quit, false);
}
