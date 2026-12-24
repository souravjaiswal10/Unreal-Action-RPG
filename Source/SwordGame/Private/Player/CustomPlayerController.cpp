// Fill out your copyright notice in the Description page of Project Settings.

#include "Player/CustomPlayerController.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Character/PlayerCharacter.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/Character.h"
#include "GameplayTags/Tags.h"
#include "Kismet/KismetSystemLibrary.h"

void ACustomPlayerController::SetupInputComponent() {
    Super::SetupInputComponent();

    TObjectPtr<UEnhancedInputLocalPlayerSubsystem> InputSubsystem{ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer())};
    if (!IsValid(InputSubsystem))
        return;

    for (TObjectPtr<UInputMappingContext> Context : InputMappingContexts) {
        InputSubsystem->AddMappingContext(Context, 0);
    }

    TObjectPtr<UEnhancedInputComponent> EnhancedInputComponent{Cast<UEnhancedInputComponent>(InputComponent)};
    if (!IsValid(EnhancedInputComponent))
        return;

    EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ThisClass::Jump);
    EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ThisClass::StopJumping);
    EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ThisClass::Move);
    EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ThisClass::Look);
    EnhancedInputComponent->BindAction(EquipAction, ETriggerEvent::Triggered, this, &ThisClass::EKeyPressed);

    EnhancedInputComponent->BindAction(PrimaryAction, ETriggerEvent::Started, this, &ThisClass::Primary);
    EnhancedInputComponent->BindAction(SecondaryAction, ETriggerEvent::Started, this, &ThisClass::Secondary);
    EnhancedInputComponent->BindAction(TertiaryAction, ETriggerEvent::Started, this, &ThisClass::Tertiary);
    EnhancedInputComponent->BindAction(AuraAction, ETriggerEvent::Started, this, &ThisClass::Aura);
    EnhancedInputComponent->BindAction(TeleportToAction, ETriggerEvent::Started, this, &ThisClass::TeleportTo);
}

void ACustomPlayerController::Jump() {
    if (!IsAlive())
        return;
    if (!IsValid(GetCharacter()))
        return;

    GetCharacter()->Jump();
}

void ACustomPlayerController::StopJumping() {
    if (!IsAlive())
        return;
    if (!IsValid(GetCharacter()))
        return;

    GetCharacter()->StopJumping();
}

void ACustomPlayerController::Move(const FInputActionValue& Value) {
    if (!IsAlive())
        return;
    if (!IsValid(GetPawn()))
        return;
    if (TObjectPtr<APlayerCharacter> PlayerCharacter{Cast<APlayerCharacter>(GetPawn())}) {
        if (PlayerCharacter->GetActionState() != EActionState::EAS_Unoccupied) {
            return;
        }
    }
    const FVector2D MovementVector{Value.Get<FVector2D>()};

    // Find which way is forward
    const FRotator YawRotation(0.f, GetControlRotation().Yaw, 0.f);
    const FVector ForwardDirection{FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X)};
    const FVector RightDirection{FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y)};

    GetPawn()->AddMovementInput(ForwardDirection, MovementVector.Y);
    GetPawn()->AddMovementInput(RightDirection, MovementVector.X);
}

void ACustomPlayerController::Look(const FInputActionValue& Value) {
    const FVector2D LookAxisVector{Value.Get<FVector2D>()};

    AddYawInput(LookAxisVector.X);
    AddPitchInput(LookAxisVector.Y);
}

void ACustomPlayerController::EKeyPressed() {
    if (!IsAlive())
        return;
    if (TObjectPtr<APlayerCharacter> PlayerCharacter{Cast<APlayerCharacter>(GetPawn())}) {
        PlayerCharacter->EquipWeapon();
    }
}

void ACustomPlayerController::Primary() {
    ActivateAbility(Tags::Abilities::Primary);

    if (TObjectPtr<APlayerCharacter> PlayerCharacter{Cast<APlayerCharacter>(GetPawn())}) {
        PlayerCharacter->Attack();
    }
}

void ACustomPlayerController::Secondary() {
    ActivateAbility(Tags::Abilities::Secondary);
}

void ACustomPlayerController::Tertiary() {
    ActivateAbility(Tags::Abilities::Tertiary);
}

void ACustomPlayerController::Aura() {
    ActivateAbility(Tags::Abilities::Aura);
}

void ACustomPlayerController::TeleportTo() {
    ActivateAbility(Tags::Abilities::Effects::TeleportTo);
}

void ACustomPlayerController::ActivateAbility(const FGameplayTag& AbilityTag) const {
    if (!IsAlive())
        return;
    TObjectPtr<UAbilitySystemComponent> ASC{UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn())};
    if (!IsValid(ASC))
        return;
    ASC->TryActivateAbilitiesByTag(AbilityTag.GetSingleTagContainer());
}

bool ACustomPlayerController::IsAlive() const {
    TObjectPtr<ABaseCharacter> BaseCharacter{Cast<ABaseCharacter>(GetPawn())};
    if (!IsValid(BaseCharacter))
        return false;
    return BaseCharacter->IsAlive();
}

void ACustomPlayerController::Client_QuitSession_Implementation() {
    UKismetSystemLibrary::QuitGame(GetWorld(), this, EQuitPreference::Quit, false);
}
