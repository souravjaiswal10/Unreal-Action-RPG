// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayTags/Tags.h"
#include "Kismet/KismetSystemLibrary.h"
#include "GASBlueprintFunctionLibrary.generated.h"


UENUM(BlueprintType)
enum class EHitDirection : uint8
{
    Left,
    Right,
    Forward,
    Back
};

USTRUCT(BlueprintType)
struct FClosestActorWithTagResult {
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite)
    TWeakObjectPtr<AActor> Actor{};

    UPROPERTY(BlueprintReadWrite)
    float Distance{0.f};
};

/**
 * 
 */
UCLASS()
class SWORDGAME_API UGASBlueprintFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
    UFUNCTION(BlueprintPure)
    static EHitDirection GetHitDirection(const FVector& TargetForward, const FVector& ToInstigator);

    UFUNCTION(BlueprintPure)
    static FName GetHitDirectionName(const EHitDirection& HitDirection);

    UFUNCTION(BlueprintPure)
    static FName GetDeathSectionName();

    UFUNCTION(BlueprintCallable, Category = "Sword|Abilities|Gameplay")
    static void SendGameplayEvents(const TArray<AActor*>& ActorsHit, const FGameplayTag EventTag, const FGameplayEventData Payload);

    UFUNCTION(BlueprintCallable, Category = "Sword|Abilities|Gameplay")
    static void SendDamageEventToPlayer(AActor* Target, const TSubclassOf<UGameplayEffect>& DamageEffect, UPARAM(ref) FGameplayEventData& Payload,
        const FGameplayTag& DataTag, float Damage, const FGameplayTag& EventTagOverride, UObject* OptionalParticleSystem = nullptr);

    UFUNCTION(BlueprintCallable, Category = "Sword|Abilities|Gameplay")
    static void SendDamageEventToPlayers(TArray<AActor*> Targets, const TSubclassOf<UGameplayEffect>& DamageEffect, UPARAM(ref) FGameplayEventData& Payload,
        const FGameplayTag& DataTag, float Damage, const FGameplayTag& EventTagOverride, UObject* OptionalParticleSystem = nullptr);

    UFUNCTION(BlueprintCallable)
    static FClosestActorWithTagResult FindClosestActorWithTag(UObject* WorldContextObject, const FVector& Origin, const FName& Tag, float SearchRange);

    UFUNCTION(BlueprintCallable, Category = "Sword|Abilities|Secondary|Overlap")
    static TArray<AActor*> HitBoxOverlapTest(AActor* AvatarActor, float HitBoxRadius, float HitBoxForwardOffset, float HitBoxElevationOffset, bool bDrawDebugs);

    static void DrawHitBoxOverlapDebugs(
        const UObject* WorldContextObject, const TArray<FOverlapResult>& OverlapResults, const FVector& HitBoxLocation, float HitBoxRadius);

    UFUNCTION(BlueprintCallable, Category = "Sword|Abilities|Secondary|Knockback")
    static TArray<AActor*> ApplyKnockback(AActor* AvatarActor, const TArray<AActor*>& HitActors, float InnerRadius, float OuterRadius,
        float LaunchForceMagnitude, float RotationAngle = 45.f, bool bDrawDebugs = false);
};
