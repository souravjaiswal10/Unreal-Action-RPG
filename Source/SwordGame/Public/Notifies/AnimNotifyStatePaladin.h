// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "AnimNotifyStatePaladin.generated.h"

/** Sweeps the paladin weapon socket and sends paladin-specific hit events during attacks. */
UCLASS()
class SWORDGAME_API UAnimNotifyStatePaladin : public UAnimNotifyState
{
	GENERATED_BODY()
	
public:
    /** Traces the weapon during this animation tick and notifies hit players. */
    virtual void NotifyTick(
        USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;

private:
    UPROPERTY(EditAnywhere, Category = "Sword|Debugs")
    bool bDrawDebugs{true};

    UPROPERTY(EditAnywhere, Category = "Sword|Socket")
    FName SocketName{"Weapon_Trails"};

    UPROPERTY(EditAnywhere, Category = "Sword|Socket")
    float SocketExtensionOffset{40.f};

    UPROPERTY(EditAnywhere, Category = "Sword|Socket")
    float SphereTraceRadius{60.f};

    /** Sweeps a sphere from the configured weapon socket and returns the hits. */
    TArray<FHitResult> PerformSphereTrace(USkeletalMeshComponent* MeshComp) const;

    /** Sends paladin trace events to living players in the hit list. */
    void SendEventsToActors(USkeletalMeshComponent* MeshComp, const TArray<FHitResult>& Hits) const;
};
