// Fill out your copyright notice in the Description page of Project Settings.

#include "AbilitySystem/Abilities/Enemy/HitReactAbility.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "Utils/GASBlueprintFunctionLibrary.h"

void UHitReactAbility::CacheHitDirectionVectors(AActor* Instigator, const FVector& ImpactPoint) {
    AvatarForward = GetAvatarActorFromActorInfo()->GetActorForwardVector();

    /*UE_LOG(LogTemp, Warning, TEXT("GetAvatarActorFromActorInfo(): %s"), *GetAvatarActorFromActorInfo()->GetName());
    UE_LOG(LogTemp, Warning, TEXT("Instigator: %s"), *Instigator->GetName());*/

    const FVector AvatarLocation{GetAvatarActorFromActorInfo()->GetActorLocation()};
    const FVector InstigatorLocation{Instigator->GetActorLocation()};

    ToInstigator = InstigatorLocation - AvatarLocation;
    ToInstigator.Normalize();

    GetHit(ImpactPoint, Instigator);
}

void UHitReactAbility::GetHit(const FVector& ImpactPoint, AActor* Instigator) {
    const FVector Forward{GetAvatarActorFromActorInfo()->GetActorForwardVector()};
    const FVector ActorLocation{GetAvatarActorFromActorInfo()->GetActorLocation()};

    // Lower Impact Point to the Enemy's Actor Location Z
    const FVector ImpactLowered(ImpactPoint.X, ImpactPoint.Y, ActorLocation.Z);
    const FVector ToHit{(ImpactLowered - ActorLocation).GetSafeNormal()};

    EHitDirection HitDirection{UGASBlueprintFunctionLibrary::GetHitDirection(Forward, ToHit)};

    FGameplayEventData Payload;
    Payload.Instigator = Instigator;
    Payload.OptionalObject = GetAvatarActorFromActorInfo();
}