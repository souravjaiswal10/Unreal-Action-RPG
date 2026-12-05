// Fill out your copyright notice in the Description page of Project Settings.

#include "Utils/GASBlueprintFunctionLibrary.h"

#include "AbilitySystem/GASAttributeSet.h"
#include "Character/BaseCharacter.h"
#include "Character/EnemyCharacter.h"
#include "Engine/OverlapResult.h"
#include "InterchangeTranslatorBase.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

// Not required. Check again. Knockback.
#include "Chaos/Deformable/ChaosDeformableSolverProxy.h"
#include "ToolContextInterfaces.h"

EHitDirection UGASBlueprintFunctionLibrary::GetHitDirection(const FVector& TargetForward, const FVector& ToInstigator) {
    const double Dot{FVector::DotProduct(TargetForward, ToInstigator)};
    // if (Dot < -0.5f) {
    //     return EHitDirection::Back;
    // }
    // if (Dot < 0.5f) {
    //     // Either Left or Right
    //     const FVector Cross = FVector::CrossProduct(TargetForward, ToInstigator);
    //     if (Cross.Z < 0.f) {
    //         return EHitDirection::Left;
    //     }
    //     return EHitDirection::Right;
    // }
    // return EHitDirection::Forward;

    // Forward * ToHit = |Forward||ToHit| * cos(theta)
    // |Forward| = 1, |ToHit| = 1, so Forward * ToHit = cos(theta)
    const double CosTheta = FVector::DotProduct(TargetForward, ToInstigator);
    // Take the inverse cosine (arc-cosine) of cos(theta) to get theta
    double Theta{FMath::Acos(CosTheta)};
    // convert from radians to degrees
    Theta = FMath::RadiansToDegrees(Theta);

    // if CrossProduct points down, Theta should be negative
    const FVector CrossProduct{FVector::CrossProduct(TargetForward, ToInstigator)};
    if (CrossProduct.Z < 0) {
        Theta *= -1.f;
    }
    EHitDirection HitDirection{EHitDirection::Back};
    if (Theta >= -45.f && Theta < 45.f) {
        HitDirection = EHitDirection::Forward;
    } else if (Theta >= -135.f && Theta < -45.f) {
        HitDirection = EHitDirection::Left;
    } else if (Theta >= 45.f && Theta < 135.f) {
        HitDirection = EHitDirection::Right;
    }
    return HitDirection;
}

FName UGASBlueprintFunctionLibrary::GetHitDirectionName(const EHitDirection& HitDirection) {
    switch (HitDirection) {
        case EHitDirection::Left:
            return FName("Left");
        case EHitDirection::Right:
            return FName("Right");
        case EHitDirection::Forward:
            return FName("Forward");
        case EHitDirection::Back:
            return FName("Back");
        default:
            return FName("None");
    }
}

FName UGASBlueprintFunctionLibrary::GetDeathSectionName() {
    const int32 Selection{FMath::RandRange(0, 4)};
    FName SectionName{FName()};
    switch (Selection) {
        case 0:
            SectionName = FName("Death 1");
            break;
        case 1:
            SectionName = FName("Death 2");
            break;
        case 2:
            SectionName = FName("Death 3");
            break;
        case 3:
            SectionName = FName("Death 4");
            break;
        case 4:
            SectionName = FName("Death 5");
            break;
        default:
            break;
    }
    return SectionName;
}

void UGASBlueprintFunctionLibrary::SendGameplayEvents(const TArray<AActor*>& ActorsHit, const FGameplayTag EventTag, const FGameplayEventData Payload) {
    for (AActor* HitActor : ActorsHit) {
        UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(HitActor, EventTag, Payload);
    }
}

void UGASBlueprintFunctionLibrary::SendDamageEventToPlayer(AActor* Target, const TSubclassOf<UGameplayEffect>& DamageEffect,
    UPARAM(ref) FGameplayEventData& Payload, const FGameplayTag& DataTag, float Damage, const FGameplayTag& EventTagOverride, UObject* OptionalParticleSystem) {
    TObjectPtr<ABaseCharacter> PlayerCharacter{Cast<ABaseCharacter>(Target)};
    if (!IsValid(PlayerCharacter))
        return;
    if (!PlayerCharacter->IsAlive())
        return;

    FGameplayTag EventTag;
    if (!EventTagOverride.MatchesTagExact(Tags::None)) {
        EventTag = EventTagOverride;
    } else {
        TObjectPtr<UGASAttributeSet> AttributeSet{Cast<UGASAttributeSet>(PlayerCharacter->GetAttributeSet())};
        if (!IsValid(AttributeSet))
            return;

        const bool bLethal{AttributeSet->GetHealth() - Damage <= 0.f};
        EventTag = bLethal ? Tags::Events::Player::Death : Tags::Events::Player::HitReact;
    }

    Payload.OptionalObject = OptionalParticleSystem;
    UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(PlayerCharacter, EventTag, Payload);

    UAbilitySystemComponent* TargetASC{PlayerCharacter->GetAbilitySystemComponent()};
    if (!IsValid(TargetASC))
        return;

    FGameplayEffectContextHandle ContextHandle{TargetASC->MakeEffectContext()};
    FGameplayEffectSpecHandle SpecHandle{TargetASC->MakeOutgoingSpec(DamageEffect, 1.f, ContextHandle)};

    UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, DataTag, -Damage);

    TargetASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
}

void UGASBlueprintFunctionLibrary::SendDamageEventToPlayers(TArray<AActor*> Targets, const TSubclassOf<UGameplayEffect>& DamageEffect,
    UPARAM(ref) FGameplayEventData& Payload, const FGameplayTag& DataTag, float Damage, const FGameplayTag& EventTagOverride, UObject* OptionalParticleSystem) {

    for (AActor* Target : Targets) {
        SendDamageEventToPlayer(Target, DamageEffect, Payload, DataTag, Damage, EventTagOverride, OptionalParticleSystem);
    }
}

FClosestActorWithTagResult UGASBlueprintFunctionLibrary::FindClosestActorWithTag(
    UObject* WorldContextObject, const FVector& Origin, const FName& Tag, float SearchRange) {
    TArray<AActor*> ActorsWithTag{};
    UGameplayStatics::GetAllActorsWithTag(WorldContextObject, Tag, ActorsWithTag);

    float ClosestDistance{TNumericLimits<float>::Max()};
    AActor* ClosestActor{nullptr};

    for (AActor* Actor : ActorsWithTag) {
        if (!IsValid(Actor))
            continue;
        TObjectPtr<ABaseCharacter> BaseCharacter{Cast<ABaseCharacter>(Actor)};
        if (!IsValid(BaseCharacter) || !BaseCharacter->IsAlive())
            continue;

        const double Distance{FVector::Dist(Origin, Actor->GetActorLocation())};

        if (ABaseCharacter* SearchingCharacter{Cast<ABaseCharacter>(WorldContextObject)}; IsValid(SearchingCharacter)) {
            if (Distance > SearchingCharacter->SearchRange)
                continue;
        }

        if (Distance < ClosestDistance) {
            ClosestDistance = Distance;
            ClosestActor = Actor;
        }
    }

    FClosestActorWithTagResult Result;
    Result.Actor = ClosestActor;
    Result.Distance = ClosestDistance;

    return Result;
}

TArray<AActor*> UGASBlueprintFunctionLibrary::HitBoxOverlapTest(
    AActor* AvatarActor, float HitBoxRadius, float HitBoxForwardOffset, float HitBoxElevationOffset, bool bDrawDebugs) {
    if (!IsValid(AvatarActor))
        return TArray<AActor*>();

    // Ensure that the overlap test ignores the Avatar Actor
    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(AvatarActor);

    FCollisionResponseParams ResponseParams;
    ResponseParams.CollisionResponse.SetAllChannels(ECR_Ignore);
    ResponseParams.CollisionResponse.SetResponse(ECC_Pawn, ECR_Block);

    TArray<FOverlapResult> OverlapResults;
    FCollisionShape Sphere{FCollisionShape::MakeSphere(HitBoxRadius)};

    const FVector Forward{AvatarActor->GetActorForwardVector() * HitBoxForwardOffset};
    const FVector HitBoxLocation{AvatarActor->GetActorLocation() + Forward + FVector(0.f, 0.f, HitBoxElevationOffset)};

    TObjectPtr<UWorld> World{GEngine->GetWorldFromContextObject(AvatarActor, EGetWorldErrorMode::LogAndReturnNull)};
    if (!IsValid(World))
        return TArray<AActor*>();
    World->OverlapMultiByChannel(OverlapResults, HitBoxLocation, FQuat::Identity, ECC_Visibility, Sphere, QueryParams, ResponseParams);

    TArray<AActor*> ActorsHit;
    for (const FOverlapResult& Result : OverlapResults) {
        TObjectPtr<ABaseCharacter> BaseCharacter{Cast<ABaseCharacter>(Result.GetActor())};
        if (!IsValid(BaseCharacter))
            continue;
        if (!BaseCharacter->IsAlive())
            continue;
        ActorsHit.AddUnique(BaseCharacter);
    }

    if (bDrawDebugs) {
        DrawHitBoxOverlapDebugs(AvatarActor, OverlapResults, HitBoxLocation, HitBoxRadius);
    }

    return ActorsHit;
}

void UGASBlueprintFunctionLibrary::DrawHitBoxOverlapDebugs(
    const UObject* WorldContextObject, const TArray<FOverlapResult>& OverlapResults, const FVector& HitBoxLocation, float HitBoxRadius) {
    TObjectPtr<UWorld> World{GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull)};
    if (!IsValid(World))
        return;

    DrawDebugSphere(World, HitBoxLocation, HitBoxRadius, 16, FColor::Red, false, 3.f);

    for (const FOverlapResult& Result : OverlapResults) {
        if (IsValid(Result.GetActor())) {
            FVector DebugLocation = Result.GetActor()->GetActorLocation();
            DebugLocation.Z += 100.f;
            DrawDebugSphere(World, DebugLocation, 30.f, 10, FColor::Green, false, 3.f);
        }
    }
}

TArray<AActor*> UGASBlueprintFunctionLibrary::ApplyKnockback(AActor* AvatarActor, const TArray<AActor*>& HitActors, float InnerRadius, float OuterRadius,
    float LaunchForceMagnitude, float RotationAngle, bool bDrawDebugs) {
    for (AActor* HitActor : HitActors) {
        TObjectPtr<ACharacter> HitCharacter{Cast<ACharacter>(HitActor)};
        if (!IsValid(HitCharacter) || !IsValid(AvatarActor))
            return TArray<AActor*>();

        const FVector HitCharacterLocation{HitCharacter->GetActorLocation()};
        const FVector AvatarLocation{AvatarActor->GetActorLocation()};

        const FVector ToHitActor{HitCharacterLocation - AvatarLocation};
        const double Distance{FVector::Dist(AvatarLocation, HitCharacterLocation)};

        float LaunchForce{0.f};
        if (Distance > OuterRadius)
            continue;
        if (Distance <= InnerRadius) {
            LaunchForce = LaunchForceMagnitude;
        } else {
            const FVector2D FalloffRange(InnerRadius, OuterRadius);      // input range
            const FVector2D LaunchForceRange(LaunchForceMagnitude, 0.f); // output range
            LaunchForce = FMath::GetMappedRangeValueClamped(FalloffRange, LaunchForceRange, Distance);
        }
        if (bDrawDebugs)
            GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, FString::Printf(TEXT("LaunchForce: %f"), LaunchForce));

        FVector KnockbackForce{ToHitActor.GetSafeNormal()};
        KnockbackForce.Z = 0.f;

        // Rotate the knockback force vector by the specified rotation angle around the right vector of the character
        const FVector Right{KnockbackForce.RotateAngleAxis(90.f, FVector::UpVector)};
        // Negative RotationAngle will angle it upward and not downward.
        KnockbackForce = KnockbackForce.RotateAngleAxis(-RotationAngle, Right) * LaunchForce;

        if (bDrawDebugs) {
            TObjectPtr<UWorld> World{GEngine->GetWorldFromContextObject(AvatarActor, EGetWorldErrorMode::LogAndReturnNull)};
            DrawDebugDirectionalArrow(World, HitCharacterLocation, HitCharacterLocation + KnockbackForce, 100.f, FColor::Green, false, 3.f);
        }

        if (TObjectPtr<AEnemyCharacter> EnemyCharacter{Cast<AEnemyCharacter>(HitCharacter)}; IsValid(EnemyCharacter)) {
            EnemyCharacter->StopMovementUntilLanded();
        }

        HitCharacter->LaunchCharacter(KnockbackForce, true, true);
    }
    return HitActors;
}
