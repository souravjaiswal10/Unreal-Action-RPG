// Fill out your copyright notice in the Description page of Project Settings.


#include "GameObjects/Projectile.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Character/PlayerCharacter.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "GameplayTags/Tags.h"
#include "Utils/GASBlueprintFunctionLibrary.h"

// Sets default values
AProjectile::AProjectile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
    ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>("ProjectileMovement");
}

void AProjectile::NotifyActorBeginOverlap(AActor* OtherActor) {
    Super::NotifyActorBeginOverlap(OtherActor);

    TObjectPtr<APlayerCharacter> PlayerCharacter{Cast<APlayerCharacter>(OtherActor)};
    if (!IsValid(PlayerCharacter))
        return;
    if (!PlayerCharacter->IsAlive())
        return;
    TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent{PlayerCharacter->GetAbilitySystemComponent()};
    if (!IsValid(AbilitySystemComponent) || !HasAuthority())
        return;

    FGameplayEventData Payload;
    Payload.Instigator = GetOwner();
    Payload.Target = PlayerCharacter;

    UGASBlueprintFunctionLibrary::SendDamageEventToPlayer(PlayerCharacter, DamageEffect, Payload, Tags::SetByCaller::Projectile, Damage, Tags::None);

    SpawnImpactEffects();
    Destroy();
}

