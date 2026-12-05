// Fill out your copyright notice in the Description page of Project Settings.

#include "AbilitySystem/Abilities/Player/TertiaryGameplayAbility.h"

#include "AbilitySystemComponent.h"
#include "Character/PlayerCharacter.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Character.h"
#include "GameplayTags/Tags.h"
#include "Kismet/GameplayStatics.h"
#include "Utils/OrbitMovement.h"

UTertiaryGameplayAbility::UTertiaryGameplayAbility() {
    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
    NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
}

void UTertiaryGameplayAbility::SpawnOrbitingAxe() {
    TObjectPtr<AActor> AvatarActor{GetAvatarActorFromActorInfo()};
    TObjectPtr<APlayerCharacter> Character{Cast<APlayerCharacter>(AvatarActor)};
    TObjectPtr<UWorld> World{GetWorld()};

    if (!IsValid(Character) || !IsValid(World) || !IsValid(OrbitingAxeClass)) {
        EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
        return;
    }

    // 1. Hide the equipped axe in the character's hand (via your replicated character/weapon method)

    // 2. Get the starting transform from the hand socket
    FTransform SpawnTransform{Character->GetActorTransform()};
    if (USkeletalMeshComponent* CharMesh = Character->GetMesh()) {
        if (CharMesh->DoesSocketExist(HandSocketName)) {
            SpawnTransform = CharMesh->GetSocketTransform(HandSocketName);
        }
    }

    // 3. Deferred spawn so Owner is set BEFORE BeginPlay() runs
    TObjectPtr<AOrbitMovement> SpawnedAxe{World->SpawnActorDeferred<AOrbitMovement>(OrbitingAxeClass, SpawnTransform,
        Character, // Owner (used as the orbit center in AOrbitMovement)
        Character, // Instigator
        ESpawnActorCollisionHandlingMethod::AlwaysSpawn)};

    if (SpawnedAxe) {
        // Bind to OnDestroyed so the ability knows when the axe finishes its orbit
        SpawnedAxe->OnDestroyed.AddDynamic(this, &UTertiaryGameplayAbility::OnOrbitingAxeFinished);

        Character->SetEquippedWeaponHidden(true);
        Character->SetActiveOrbitingAxe(SpawnedAxe);

        TObjectPtr<UAbilitySystemComponent> ASC{Character->GetAbilitySystemComponent()};
        FGameplayEffectContextHandle ContextHandle{ASC->MakeEffectContext()};
        FGameplayEffectSpecHandle SpecHandle{ASC->MakeOutgoingSpec(TertiaryEffect, 1.f, ContextHandle)};
        ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());

        // Complete the spawn (triggers BeginPlay on AOrbitMovement)
        UGameplayStatics::FinishSpawningActor(SpawnedAxe, SpawnTransform);
    } else {
        EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
    }
}

void UTertiaryGameplayAbility::OnOrbitingAxeFinished(AActor* DestroyedActor) {
    // Server runs this when AOrbitMovement calls Destroy() at the end of its orbit
    // EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
    UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(GetAvatarActorFromActorInfo(), Tags::Events::Player::Combat::TertiaryAttack, {});
}

void UTertiaryGameplayAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
    const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) {
    Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

    // Commit cooldown and resource cost
    if (!CommitAbility(Handle, ActorInfo, ActivationInfo)) {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }

    // Spawn the replicated actor ONLY on the server
    if (HasAuthority(&ActivationInfo)) {
        // SpawnOrbitingAxe();
    }
}

void UTertiaryGameplayAbility::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
    const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) {
    // Unhide the equipped axe in the character's hand on the server (replicated to clients)
    if (HasAuthority(&ActivationInfo)) {
        if (APlayerCharacter* Character = Cast<APlayerCharacter>(GetAvatarActorFromActorInfo())) {
            Character->SetActiveOrbitingAxe(nullptr);
            Character->SetEquippedWeaponHidden(false);
        }
    }

    Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}