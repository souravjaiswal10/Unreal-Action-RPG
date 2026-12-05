// Fill out your copyright notice in the Description page of Project Settings.

#include "AbilitySystem/CustomAbilitySystemComponent.h"

#include "GameplayTags/Tags.h"

void UCustomAbilitySystemComponent::OnGiveAbility(FGameplayAbilitySpec& AbilitySpec) {
    Super::OnGiveAbility(AbilitySpec);

    HandleAutoActivatedAbility(AbilitySpec);
}

void UCustomAbilitySystemComponent::OnRep_ActivateAbilities() {
    Super::OnRep_ActivateAbilities();

    // Lock the scope to prevent any abilities from being activated/removed dynamically while we are iterating through the list of activatable abilities
    FScopedAbilityListLock ActiveScopeLock(*this);
    for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities()) {
        HandleAutoActivatedAbility(AbilitySpec);
    }
}

void UCustomAbilitySystemComponent::SetAbilityLevel(TSubclassOf<UGameplayAbility> AbilityClass, int32 Level) {
    if (!IsValid(GetAvatarActor()) || !GetAvatarActor()->HasAuthority())
        return;

    if (FGameplayAbilitySpec* AbilitySpec{FindAbilitySpecFromClass(AbilityClass)}) {
        AbilitySpec->Level = Level;
        MarkAbilitySpecDirty(*AbilitySpec);
    }
}

void UCustomAbilitySystemComponent::AddToAbilityLevel(TSubclassOf<UGameplayAbility> AbilityClass, int32 Level) {
    if (!IsValid(GetAvatarActor()) || !GetAvatarActor()->HasAuthority())
        return;

    if (FGameplayAbilitySpec* AbilitySpec{FindAbilitySpecFromClass(AbilityClass)}) {
        AbilitySpec->Level += Level;
        MarkAbilitySpecDirty(*AbilitySpec);
    }
}

void UCustomAbilitySystemComponent::HandleAutoActivatedAbility(const FGameplayAbilitySpec& AbilitySpec) {
    if (!IsValid(AbilitySpec.Ability))
        return;
    // Check if the ability has the "ActivateOnGiven" tag
    for (const FGameplayTag& Tag : AbilitySpec.Ability->GetAssetTags()) {
        if (Tag.MatchesTagExact(Tags::Abilities::ActivateOnGiven)) {
            TryActivateAbility(AbilitySpec.Handle);
            return;
        }
    }
}
