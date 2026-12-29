// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayTags/Tags.h"
#include "Kismet/KismetSystemLibrary.h"
#include "GASBlueprintFunctionLibrary.generated.h"


/** Relative direction from which a character was hit. */
UENUM(BlueprintType)
enum class EHitDirection : uint8
{
    Left,
    Right,
    Forward,
    Back
};

/** Closest living tagged actor found by a world search, with its distance. */
USTRUCT(BlueprintType)
struct FClosestActorWithTagResult {
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite)
    TWeakObjectPtr<AActor> Actor{};

    UPROPERTY(BlueprintReadWrite)
    float Distance{0.f};
};

/** Shared Blueprint helpers for gameplay events, damage, hit directions, and combat queries. */
UCLASS()
class SWORDGAME_API UGASBlueprintFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
    /** Classifies the instigator direction relative to the target's forward vector. */
    UFUNCTION(BlueprintPure)
    static EHitDirection GetHitDirection(const FVector& TargetForward, const FVector& ToInstigator);

    /** Converts a hit direction enum to its animation section name. */
    UFUNCTION(BlueprintPure)
    static FName GetHitDirectionName(const EHitDirection& HitDirection);

    /** Chooses a random death montage section name. */
    UFUNCTION(BlueprintPure)
    static FName GetDeathSectionName();

    /** Sends the same tagged gameplay event to each actor in the hit list. */
    UFUNCTION(BlueprintCallable, Category = "Sword|Abilities|Gameplay")
    static void SendGameplayEvents(const TArray<AActor*>& ActorsHit, const FGameplayTag EventTag, const FGameplayEventData Payload);

    /** Sends hit/death events and applies a set-by-caller damage effect to one living character. */
    UFUNCTION(BlueprintCallable, Category = "Sword|Abilities|Gameplay")
    static void SendDamageEventToPlayer(AActor* Target, const TSubclassOf<UGameplayEffect>& DamageEffect, UPARAM(ref) FGameplayEventData& Payload,
        const FGameplayTag& DataTag, float Damage, const FGameplayTag& EventTagOverride, UObject* OptionalParticleSystem = nullptr);

    /** Sends the damage event and applies its effect to each living target. */
    UFUNCTION(BlueprintCallable, Category = "Sword|Abilities|Gameplay")
    static void SendDamageEventToPlayers(TArray<AActor*> Targets, const TSubclassOf<UGameplayEffect>& DamageEffect, UPARAM(ref) FGameplayEventData& Payload,
        const FGameplayTag& DataTag, float Damage, const FGameplayTag& EventTagOverride, UObject* OptionalParticleSystem = nullptr);

    /** Finds the nearest living actor with the specified tag. */
    UFUNCTION(BlueprintCallable)
    static FClosestActorWithTagResult FindClosestActorWithTag(UObject* WorldContextObject, const FVector& Origin, const FName& Tag, float SearchRange);

    /** Returns living characters overlapping a sphere positioned ahead of the avatar. */
    UFUNCTION(BlueprintCallable, Category = "Sword|Abilities|Secondary|Overlap")
    static TArray<AActor*> HitBoxOverlapTest(AActor* AvatarActor, float HitBoxRadius, float HitBoxForwardOffset, float HitBoxElevationOffset, bool bDrawDebugs);

    /** Draws the hit sphere and actors found by the overlap query for debugging. */
    static void DrawHitBoxOverlapDebugs(
        const UObject* WorldContextObject, const TArray<FOverlapResult>& OverlapResults, const FVector& HitBoxLocation, float HitBoxRadius);

    /** Launches hit characters with force that falls off between the inner and outer radii. */
    UFUNCTION(BlueprintCallable, Category = "Sword|Abilities|Secondary|Knockback")
    static TArray<AActor*> ApplyKnockback(AActor* AvatarActor, const TArray<AActor*>& HitActors, float InnerRadius, float OuterRadius,
        float LaunchForceMagnitude, float RotationAngle = 45.f, bool bDrawDebugs = false);
};
