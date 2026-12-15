// Fill out your copyright notice in the Description page of Project Settings.

#include "AbilitySystem/Abilities/Player/PrimaryGameplayAbility.h"

#include "Engine/OverlapResult.h"
#include "Items/Weapons/Weapon.h"
#include "SwordGame/DebugMacros.h"
#include "Utils/GASBlueprintFunctionLibrary.h"

TArray<AActor*> UPrimaryGameplayAbility::HitBoxOverlapTest(FGameplayEventData Payload) {
    TArray<AActor*> ActorsToIgnore;
    ActorsToIgnore.Add(GetAvatarActorFromActorInfo());

    const auto* weaponObject{Cast<AWeapon>(Payload.OptionalObject)};
    auto weapon{const_cast<AWeapon*>(weaponObject)};
    if (!IsValid(weapon)) {
        return TArray<AActor*>();
    }

    TArray<AActor*> ActorsHit{};

    FHitResult BoxHit{};
    UKismetSystemLibrary::BoxTraceSingle(weapon, weapon->GetCurrentWeaponTrace().Start, weapon->GetCurrentWeaponTrace().End, FVector(15.f, 25.f, 10.f),
        weapon->GetBoxTraceStart()->GetComponentRotation(), ETraceTypeQuery::TraceTypeQuery1, false, ActorsToIgnore, EDrawDebugTrace::ForDuration, BoxHit,
        true);

    ActorsHit.AddUnique(BoxHit.GetActor());
    weapon->GetCurrentWeaponTrace().ImpactPoint = BoxHit.ImpactPoint;
    if (bDrawDebugs) {
        DRAW_SPHERE_COLOR(BoxHit.ImpactPoint, FColor::Orange);
    }
    weapon->CreateFields(BoxHit.ImpactPoint);
    return ActorsHit;
}
