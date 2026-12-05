// Fill out your copyright notice in the Description page of Project Settings.

#include "AbilitySystem/Abilities/Player/PrimaryGameplayAbility.h"

#include "Engine/OverlapResult.h"
#include "Items/Weapons/Weapon.h"
#include "SwordGame/DebugMacros.h"
#include "Utils/GASBlueprintFunctionLibrary.h"

TArray<AActor*> UPrimaryGameplayAbility::HitBoxOverlapTest(FGameplayEventData Payload) {
    TArray<AActor*> ActorsToIgnore;
    ActorsToIgnore.Add(GetAvatarActorFromActorInfo());

    const auto* weapon = Cast<AWeapon>(Payload.OptionalObject);
    if (IsValid(weapon)) {
        auto start = weapon->GetCurrentWeaponTrace().Start;
    }

    TArray<AActor*> ActorsHit{};

    FHitResult BoxHit{};
    UKismetSystemLibrary::BoxTraceSingle(weapon, weapon->GetCurrentWeaponTrace().Start, weapon->GetCurrentWeaponTrace().Start, FVector(5.f, 5.f, 5.f),
        weapon->GetBoxTraceStart()->GetComponentRotation(), ETraceTypeQuery::TraceTypeQuery1, false, ActorsToIgnore, EDrawDebugTrace::ForDuration, BoxHit,
        true);

    ActorsHit.AddUnique(BoxHit.GetActor());

    if (bDrawDebugs) {
        DRAW_SPHERE_COLOR(BoxHit.ImpactPoint, FColor::Orange);
    }
    weapon->CreateFields(BoxHit.ImpactPoint);
    return ActorsHit;
}
