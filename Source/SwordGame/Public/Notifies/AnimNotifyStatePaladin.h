// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "AnimNotifyStatePaladin.generated.h"

/**
 * 
 */
UCLASS()
class SWORDGAME_API UAnimNotifyStatePaladin : public UAnimNotifyState
{
	GENERATED_BODY()
	
public:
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

    TArray<FHitResult> PerformSphereTrace(USkeletalMeshComponent* MeshComp) const;
    void SendEventsToActors(USkeletalMeshComponent* MeshComp, const TArray<FHitResult>& Hits) const;
};
