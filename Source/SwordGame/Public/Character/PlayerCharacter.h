// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Character/BaseCharacter.h"
#include "CharacterStates.h"
#include "CoreMinimal.h"

#include "PlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UAnimMontage;
class AItem;
class AWeapon;
class AOrbitMovement;

/**
 * Player-controlled character with camera, weapon handling, and PlayerState-based abilities.
 */
UCLASS()
class SWORDGAME_API APlayerCharacter : public ABaseCharacter {
    GENERATED_BODY()

public:
    /** Creates the player capsule, camera rig, movement defaults, and player tag. */
    APlayerCharacter();

    /** Equips the overlapping weapon or toggles the currently equipped weapon. */
    void EquipWeapon();

    /** Starts the player's attack action when the character can attack. */
    void Attack();

    /** Returns the current action state. */
    EActionState GetActionState() const { return ActionState; }

    /** Returns the Ability System Component owned by the PlayerState. */
    virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

    /** Initializes the Ability System and grants startup abilities on the server. */
    virtual void PossessedBy(AController* NewController) override;

    /** Initializes the replicated Ability System when the PlayerState arrives on a client. */
    virtual void OnRep_PlayerState() override;

    /** Returns the attribute set owned by the PlayerState. */
    virtual UAttributeSet* GetAttributeSet() const override;

    /** Destroys the equipped weapon along with the character. */
    virtual void Destroyed() override;

    /** Restores the player to the equipped, idle state after respawn. */
    virtual void HandleRespawn() override;

    /** Updates the item currently overlapped by the character. */
    FORCEINLINE void SetOverlappingItem(AItem* Item) { OverlappingItem = Item; }

    /** Returns the currently equipped weapon. */
    FORCEINLINE AWeapon* GetEquippedWeapon() { return EquippedWeapon; }

    /** Returns the current weapon equipment state. */
    FORCEINLINE ECharacterState GetCharacterState() const { return CharacterState; }

    /** Sets replicated visibility and collision for the equipped weapon. */
    UFUNCTION(BlueprintCallable, Category = "Sword|Weapon")
    void SetEquippedWeaponHidden(bool bNewHidden);

    /** Sets the replicated orbiting axe used during the tertiary ability. */
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void SetActiveOrbitingAxe(AOrbitMovement* NewOrbitingAxe);

    /** Returns the active orbiting axe mesh, or the equipped weapon mesh as fallback. */
    UFUNCTION(BlueprintPure, Category = "Weapon")
    UMeshComponent* GetActiveAxeMesh() const;

protected:
    /** Registers replicated weapon visibility and orbiting-axe state. */
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    // Replicated boolean controlling hand weapon visibility across all clients
    UPROPERTY(ReplicatedUsing = OnRep_IsWeaponHidden)
    bool bIsWeaponHidden = false;

    /** Applies the replicated hidden state to the equipped weapon. */
    UFUNCTION()
    void OnRep_IsWeaponHidden();

    UPROPERTY(ReplicatedUsing = OnRep_ActiveOrbitingAxe, BlueprintReadOnly, Category = "Sword|Weapon")
    TObjectPtr<AOrbitMovement> ActiveOrbitingAxe{};

    /** Handles replication updates for the active orbiting axe reference. */
    UFUNCTION()
    void OnRep_ActiveOrbitingAxe();

    /** Plays a randomly selected attack montage section. */
    void PlayAttackMontage();

    /** Selects one of the configured attack montage sections. */
    UFUNCTION(BlueprintCallable)
    FName GetAttackSection() const;

    /** Plays the specified equip or unequip montage section. */
    void PlayEquipMontage(const FName& SectionName);

    /** Enables or disables collision on the equipped weapon's hit box. */
    UFUNCTION(BlueprintCallable)
    void SetWeaponCollisionEnabled(ECollisionEnabled::Type CollisionEnabled);

    /** Returns the character to the unoccupied action state. */
    UFUNCTION(BlueprintCallable)
    void AttackEnd();

    /** Returns whether the current equipment and action state permit attacking. */
    UFUNCTION(BlueprintCallable)
    bool CanAttack();

    /** Returns whether the character can start the unequip montage. */
    UFUNCTION(BlueprintCallable)
    bool CanDisArm();

    /** Returns whether the character can start the equip montage. */
    UFUNCTION(BlueprintCallable)
    bool CanArm();

    /** Attaches the equipped weapon to its back socket. */
    UFUNCTION(BlueprintCallable)
    void Disarm();

    /** Attaches the equipped weapon to its hand socket. */
    UFUNCTION(BlueprintCallable)
    void Arm();

    /** Completes an equip montage and unlocks the character action state. */
    UFUNCTION(BlueprintCallable)
    void FinishEquipping();

private:
    ECharacterState CharacterState{ECharacterState::ECS_Unequipped};

    UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
    EActionState ActionState{EActionState::EAS_Unoccupied};

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<USpringArmComponent> CameraBoom{};

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<UCameraComponent> FollowCamera{};

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sword|OverlapItem", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<AItem> OverlappingItem{};

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sword|Weapons", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<AWeapon> EquippedWeapon{};

    /**
     * Animation montages
     */
    UPROPERTY(EditDefaultsOnly, Category = "Sword|Montages|Attack")
    TObjectPtr<UAnimMontage> AttackMontage{};

    UPROPERTY(EditDefaultsOnly, Category = "Sword|Montages|Equip")
    TObjectPtr<UAnimMontage> EquipMontage{};
};
