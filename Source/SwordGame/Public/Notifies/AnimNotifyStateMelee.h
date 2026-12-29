// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "AnimNotifyStateMelee.generated.h"

/** Sweeps the melee socket during an animation window and sends hit events to enemies. */
UCLASS()
class SWORDGAME_API UAnimNotifyStateMelee : public UAnimNotifyState
{
	GENERATED_BODY()
	
public:
    /** Performs the melee sweep and dispatches enemy hit events on each notify tick. */
    virtual void NotifyTick(
        USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;

private:
    UPROPERTY(EditAnywhere, Category = "Sword|Debugs")
    bool bDrawDebugs = true;

    UPROPERTY(EditAnywhere, Category = "Sword|Socket")
    FName SocketName{"FX_Trail_01_R"};

    UPROPERTY(EditAnywhere, Category = "Sword|Socket")
    float SocketExtensionOffset{40.f};

    UPROPERTY(EditAnywhere, Category = "Sword|Socket")
    float SphereTraceRadius{60.f};

    /** Sweeps a sphere from the configured mesh socket and returns the hits. */
    TArray<FHitResult> PerformSphereTrace(USkeletalMeshComponent* MeshComp) const;

    /** Sends melee trace events to living players found by the sweep. */
    void SendEventsToActors(USkeletalMeshComponent* MeshComp, const TArray<FHitResult>& Hits) const;
};
