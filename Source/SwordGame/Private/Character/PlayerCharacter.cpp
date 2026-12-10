// Fill out your copyright notice in the Description page of Project Settings.

#include "Character/PlayerCharacter.h"

#include "Animation/AnimMontage.h"
#include "Camera/CameraComponent.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Items/Item.h"
#include "Items/Weapons/Weapon.h"
#include "Utils/OrbitMovement.h"

#include "AbilitySystem/GASAttributeSet.h"
#include "AbilitySystemComponent.h"
#include "Net/UnrealNetwork.h"
#include "Player/GASPlayerState.h"

APlayerCharacter::APlayerCharacter() {
    PrimaryActorTick.bCanEverTick = false;

    GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
    GetCharacterMovement()->JumpZVelocity = 500.f;
    GetCharacterMovement()->AirControl = 0.35f;
    GetCharacterMovement()->MaxWalkSpeed = 500.f;
    GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
    GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
    GetCharacterMovement()->BrakingDecelerationFalling = 1500.f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>("CameraBoom");
    CameraBoom->SetupAttachment(GetRootComponent());
    CameraBoom->TargetArmLength = 600.f;
    CameraBoom->bUsePawnControlRotation = true;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>("FollowCamera");
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;

    Tags.Add(SwordCharacterTags::Player);
}

UAbilitySystemComponent* APlayerCharacter::GetAbilitySystemComponent() const {
    TObjectPtr<AGASPlayerState> playerState{Cast<AGASPlayerState>(GetPlayerState())};
    if (!IsValid(playerState))
        return nullptr;

    return playerState->GetAbilitySystemComponent();
}

void APlayerCharacter::PossessedBy(AController* NewController) {
    Super::PossessedBy(NewController);

    if (!IsValid(GetAbilitySystemComponent()) || !HasAuthority())
        return;

    GetAbilitySystemComponent()->InitAbilityActorInfo(GetPlayerState(), this);
    OnASCInitialized.Broadcast(GetAbilitySystemComponent(), GetAttributeSet());
    GiveStartupAbilities();
    InitializeAttributes();

    TObjectPtr<UGASAttributeSet> AttributeSet{Cast<UGASAttributeSet>(GetAttributeSet())};
    if (!IsValid(AttributeSet))
        return;

    GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(AttributeSet->GetHealthAttribute()).AddUObject(this, &ThisClass::OnHealthChanged);
}

void APlayerCharacter::OnRep_PlayerState() {
    Super::OnRep_PlayerState();

    if (!IsValid(GetAbilitySystemComponent()))
        return;

    GetAbilitySystemComponent()->InitAbilityActorInfo(GetPlayerState(), this);
    OnASCInitialized.Broadcast(GetAbilitySystemComponent(), GetAttributeSet());

    TObjectPtr<UGASAttributeSet> GASAttributeSet{Cast<UGASAttributeSet>(GetAttributeSet())};
    if (!IsValid(GASAttributeSet))
        return;

    GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(GASAttributeSet->GetHealthAttribute()).AddUObject(this, &ThisClass::OnHealthChanged);
}

UAttributeSet* APlayerCharacter::GetAttributeSet() const {
    TObjectPtr<AGASPlayerState> playerState{Cast<AGASPlayerState>(GetPlayerState())};
    if (!IsValid(playerState))
        return nullptr;

    return playerState->GetAttributeSet();
}

void APlayerCharacter::Destroyed() {
    Super::Destroyed();

    if (IsValid(EquippedWeapon)) {
        EquippedWeapon->Destroy();
    }

    if (IsValid(GEngine)) {
        //GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, FString::Printf(TEXT("%s Destroying The Player Character!"), *GetName()));
    }
}

void APlayerCharacter::HandleRespawn() {
    Super::HandleRespawn();
    CharacterState = ECharacterState::ECS_EquippedOneHandedWeapon;
    AttackEnd();
}

void APlayerCharacter::SetEquippedWeaponHidden(bool bNewHidden) {
    // Only the server modifies replicated properties
    if (!HasAuthority())
        return;

    if (bIsWeaponHidden != bNewHidden) {
        bIsWeaponHidden = bNewHidden;

        // Manually invoke OnRep on the server so Listen Servers update immediately
        OnRep_IsWeaponHidden();
    }
}

void APlayerCharacter::SetActiveOrbitingAxe(AOrbitMovement* NewOrbitingAxe) {
    // Only the server sets replicated variables
    if (!HasAuthority())
        return;

    if (ActiveOrbitingAxe != NewOrbitingAxe) {
        ActiveOrbitingAxe = NewOrbitingAxe;

        // Manually trigger OnRep on the server so Listen Server hosts stay in sync
        OnRep_ActiveOrbitingAxe();
    }
}

UMeshComponent* APlayerCharacter::GetActiveAxeMesh() const {
    // 1. If the orbiting axe is active in the world, return its mesh
    if (ActiveOrbitingAxe) {
        return ActiveOrbitingAxe->GetAxeMesh();
    }

    // 2. Otherwise, return the equipped hand weapon's mesh
    if (EquippedWeapon) {
        return EquippedWeapon->GetItemMesh();
    }

    return nullptr;
}

void APlayerCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const {
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(APlayerCharacter, bIsWeaponHidden);
    DOREPLIFETIME(APlayerCharacter, ActiveOrbitingAxe);
}

void APlayerCharacter::OnRep_IsWeaponHidden() {
    if (EquippedWeapon) {
        EquippedWeapon->SetActorHiddenInGame(bIsWeaponHidden);

        // Optional: Also disable weapon collision while hidden so local melee overlaps don't trigger
        EquippedWeapon->SetActorEnableCollision(!bIsWeaponHidden);
    }
}

void APlayerCharacter::OnRep_ActiveOrbitingAxe() {
}

void APlayerCharacter::PlayAttackMontage() {
    TObjectPtr<UAnimInstance> AnimInstance{GetMesh()->GetAnimInstance()};
    if (AnimInstance && AttackMontage) {
        AnimInstance->Montage_Play(AttackMontage);
        const auto SectionName{GetAttackSection()};
        AnimInstance->Montage_JumpToSection(SectionName, AttackMontage);
    }
}

FName APlayerCharacter::GetAttackSection() const {
    const int32 Selection{FMath::RandRange(0, 2)};
    FName SectionName{FName()};
    switch (Selection) {
        case 0:
            SectionName = FName("Attack 1");
            break;
        case 1:
            SectionName = FName("Attack 2");
            break;
        case 2:
            SectionName = FName("Attack 3");
            break;
        default:
            break;
    }
    return SectionName;
}

void APlayerCharacter::PlayEquipMontage(const FName& SectionName) {
    TObjectPtr<UAnimInstance> AnimInstance{GetMesh()->GetAnimInstance()};

    if (AnimInstance && EquipMontage) {
        AnimInstance->Montage_Play(EquipMontage);
        AnimInstance->Montage_JumpToSection(SectionName, EquipMontage);
    }
}

void APlayerCharacter::SetWeaponCollisionEnabled(ECollisionEnabled::Type CollisionEnabled) {
    if (EquippedWeapon && EquippedWeapon->GetWeaponBox()) {
        EquippedWeapon->GetWeaponBox()->SetCollisionEnabled(CollisionEnabled);
    }
    EquippedWeapon->GetIgnoreActors().Empty();
}

void APlayerCharacter::AttackEnd() {
    ActionState = EActionState::EAS_Unoccupied;
}

bool APlayerCharacter::CanAttack() {
    return ActionState == EActionState::EAS_Unoccupied && CharacterState != ECharacterState::ECS_Unequipped;
}

bool APlayerCharacter::CanDisArm() {
    return ActionState == EActionState::EAS_Unoccupied && CharacterState != ECharacterState::ECS_Unequipped && IsValid(EquipMontage);
}

bool APlayerCharacter::CanArm() {
    return ActionState == EActionState::EAS_Unoccupied && CharacterState == ECharacterState::ECS_Unequipped && IsValid(EquipMontage);
}

void APlayerCharacter::Disarm() {
    if (EquippedWeapon) {
        EquippedWeapon->AttachMeshToSocket(GetMesh(), WeaponTags::SpineSocketAxe);
    }
}

void APlayerCharacter::Arm() {
    if (EquippedWeapon) {
        EquippedWeapon->AttachMeshToSocket(GetMesh(), WeaponTags::AxeSocket);
    }
}

void APlayerCharacter::FinishEquipping() {
    ActionState = EActionState::EAS_Unoccupied;
}

void APlayerCharacter::EquipWeapon() {
    TObjectPtr<AWeapon> OverlappingWeapon{Cast<AWeapon>(OverlappingItem)};
    if (OverlappingWeapon) {
        OverlappingWeapon->Equip(GetMesh(), WeaponTags::AxeSocket);
        OverlappingWeapon->SetWeaponOwner(this);
        CharacterState = ECharacterState::ECS_EquippedOneHandedWeapon;
        // Do not equip the same weapon again, so set the overlapping item to nullptr
        OverlappingItem = nullptr;
        EquippedWeapon = OverlappingWeapon;
    } else {
        if (CanDisArm()) {
            PlayEquipMontage("UnEquip");
            CharacterState = ECharacterState::ECS_Unequipped;
            ActionState = EActionState::EAS_EquippingWeapon;
        } else if (CanArm()) {
            PlayEquipMontage("Equip");
            CharacterState = ECharacterState::ECS_EquippedOneHandedWeapon;
            ActionState = EActionState::EAS_EquippingWeapon;
        }
    }
}

void APlayerCharacter::Attack() {
    if (CanAttack()) {
        // PlayAttackMontage();
        ActionState = EActionState::EAS_Attacking;
    }
}
