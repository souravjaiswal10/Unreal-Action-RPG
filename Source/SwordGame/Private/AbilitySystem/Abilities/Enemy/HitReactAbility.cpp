// Fill out your copyright notice in the Description page of Project Settings.

#include "AbilitySystem/Abilities/Enemy/HitReactAbility.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "Utils/GASBlueprintFunctionLibrary.h"

void UHitReactAbility::CacheHitDirectionVectors(AActor* Instigator, const FVector& ImpactPoint) {
    AvatarForward = GetAvatarActorFromActorInfo()->GetActorForwardVector();

    UE_LOG(LogTemp, Warning, TEXT("GetAvatarActorFromActorInfo(): %s"), *GetAvatarActorFromActorInfo()->GetName());
    UE_LOG(LogTemp, Warning, TEXT("Instigator: %s"), *Instigator->GetName());

    const FVector AvatarLocation{GetAvatarActorFromActorInfo()->GetActorLocation()};
    const FVector InstigatorLocation{Instigator->GetActorLocation()};

    ToInstigator = InstigatorLocation - AvatarLocation;
    ToInstigator.Normalize();

    GetHit(ImpactPoint, Instigator);
}

// [TODO] Can this be moved from Charcter to the Ability? The ability is the one that should know how to react to a hit, not the character. The character should
// just call the ability and let it handle the rest.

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

    // The Primary ability is a GameplayAbility that is owned by the player character. The gameplay event is stalled or not sent if the correct owner of the ASC
    // is not found
    //UGASBlueprintFunctionLibrary::SendGameplayEvents({Instigator}, Tags::Events::Player::Combat::HitReactEnd, Payload);
}