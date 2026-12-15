// Fill out your copyright notice in the Description page of Project Settings.

#include "Character/BaseCharacter.h"

#include "AbilitySystemComponent.h"
#include "Net/UnrealNetwork.h"
#include "Components/CapsuleComponent.h"

namespace SwordCharacterTags {
const FName Player{FName("Player")};
}

namespace WeaponTags {
const FName AxeSocket{FName("AxeSocket")};
const FName SwordSocket{FName("SwordSocket")};
const FName SpineSocketSword{FName("SpineSocketSword")};
const FName SpineSocketAxe{FName("SpineSocketAxe")};
}

// Sets default values
ABaseCharacter::ABaseCharacter() {
    // Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = true;

    // Tick and refresh bone transforms whether rendered or not - for bone updates on a dedicated server
    GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera, ECollisionResponse::ECR_Ignore);
}

void ABaseCharacter::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const {
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(ThisClass, bAlive);
}

UAbilitySystemComponent* ABaseCharacter::GetAbilitySystemComponent() const {
    return nullptr;
}

void ABaseCharacter::Destroyed() {
    Super::Destroyed();
}

void ABaseCharacter::HandleRespawn() {
    bAlive = true;
}

void ABaseCharacter::ResetAttributes() {
    checkf(IsValid(ResetAttributesEffect), TEXT("ResetAttributesEffect not set."));
    if (!IsValid(GetAbilitySystemComponent()))
        return;

    FGameplayEffectContextHandle ContextHandle{GetAbilitySystemComponent()->MakeEffectContext()};
    FGameplayEffectSpecHandle SpecHandle{GetAbilitySystemComponent()->MakeOutgoingSpec(ResetAttributesEffect, 1.f, ContextHandle)};
    GetAbilitySystemComponent()->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
}

void ABaseCharacter::GiveStartupAbilities() {
    if (!IsValid(GetAbilitySystemComponent()))
        return;

    for (const auto& Ability : StartupAbilities) {
        FGameplayAbilitySpec AbilitySpec{FGameplayAbilitySpec(Ability)};
        GetAbilitySystemComponent()->GiveAbility(AbilitySpec);
    }
}

void ABaseCharacter::InitializeAttributes() const {
    checkf(IsValid(InitializeAttributesEffect), TEXT("InitializeAttributesEffect not set."));

    FGameplayEffectContextHandle ContextHandle{GetAbilitySystemComponent()->MakeEffectContext()};
    FGameplayEffectSpecHandle SpecHandle{GetAbilitySystemComponent()->MakeOutgoingSpec(InitializeAttributesEffect, 1.f, ContextHandle)};
    GetAbilitySystemComponent()->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
}

void ABaseCharacter::OnHealthChanged(const FOnAttributeChangeData& AttributeChangeData) {
    if (AttributeChangeData.NewValue <= 0.f) {
        HandleDeath();
    }
}

void ABaseCharacter::HandleDeath() {
    bAlive = false;

    if (IsValid(GEngine)) {
        //GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, FString::Printf(TEXT("%s has died!"), *GetName()));
    }
}
