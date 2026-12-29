// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "CustomPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;
class AItem;
struct FInputActionValue;
struct FGameplayTag;

/** Maps Enhanced Input actions to player movement, equipment, and gameplay abilities. */
UCLASS()
class SWORDGAME_API ACustomPlayerController : public APlayerController {
    GENERATED_BODY()

protected:
    /** Adds configured mapping contexts and binds Enhanced Input actions. */
    virtual void SetupInputComponent() override;

    /** Starts jumping if the controlled character is alive. */
    void Jump();

    /** Stops the controlled character's jump input. */
    void StopJumping();

    /** Moves the pawn relative to the controller's yaw when actions permit movement. */
    void Move(const FInputActionValue& Value);

    /** Applies yaw and pitch input to the controller view. */
    void Look(const FInputActionValue& Value);

    /** Equips or unequips a weapon on the controlled player character. */
    void EKeyPressed();

    /** Activates the primary ability and starts the character attack action. */
    void Primary();

    /** Activates the secondary ability. */
    void Secondary();

    /** Activates the tertiary ability. */
    void Tertiary();

    /** Activates the aura ability. */
    void Aura();

    /** Activates the teleport ability. */
    void Teleport();

    /** Attempts to activate abilities matching the supplied gameplay tag. */
    void ActivateAbility(const FGameplayTag& AbilityTag) const;

    /** Returns whether the controlled pawn is a living base character. */
    bool IsAlive() const;

private:
    UPROPERTY(EditDefaultsOnly, Category = "Sword|Input")
    TArray<TObjectPtr<UInputMappingContext>> InputMappingContexts{};

    UPROPERTY(EditDefaultsOnly, Category = "Sword|Input|Movement")
    TObjectPtr<UInputAction> JumpAction{};

    UPROPERTY(EditDefaultsOnly, Category = "Sword|Input|Movement")
    TObjectPtr<UInputAction> MoveAction{};

    UPROPERTY(EditDefaultsOnly, Category = "Sword|Input|Movement")
    TObjectPtr<UInputAction> LookAction{};

    UPROPERTY(EditDefaultsOnly, Category = "Sword|Input|Abilities")
    TObjectPtr<UInputAction> EquipAction{};

    UPROPERTY(EditDefaultsOnly, Category = "Sword|Input|Abilities")
    TObjectPtr<UInputAction> PrimaryAction{};

    UPROPERTY(EditDefaultsOnly, Category = "Sword|Input|Abilities")
    TObjectPtr<UInputAction> SecondaryAction{};

    UPROPERTY(EditDefaultsOnly, Category = "Sword|Input|Abilities")
    TObjectPtr<UInputAction> TertiaryAction{};

    UPROPERTY(EditDefaultsOnly, Category = "Sword|Input|Abilities")
    TObjectPtr<UInputAction> AuraAction{};

    UPROPERTY(EditDefaultsOnly, Category = "Sword|Input|Abilities")
    TObjectPtr<UInputAction> TeleportToAction{};

public:
    /** Updates the controlled character's overlapping pickup reference. */
    void SetOverlappingItem();

    /** Requests that this client close its game session. */
    UFUNCTION(Client, Reliable)
    void Client_QuitSession();
};
