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
 *
 */
UCLASS()
class SWORDGAME_API APlayerCharacter : public ABaseCharacter {
    GENERATED_BODY()

public:
    APlayerCharacter();
    void EquipWeapon();
    void Attack();
    EActionState GetActionState() const { return ActionState; }

    virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
    virtual void PossessedBy(AController* NewController) override;
    virtual void OnRep_PlayerState() override;
    virtual UAttributeSet* GetAttributeSet() const override;
    virtual void Destroyed() override;

    virtual void HandleRespawn()override;

    FORCEINLINE void SetOverlappingItem(AItem* Item) { OverlappingItem = Item; }
    FORCEINLINE AWeapon* GetEquippedWeapon() { return EquippedWeapon; }
    FORCEINLINE ECharacterState GetCharacterState() const { return CharacterState; }

    UFUNCTION(BlueprintCallable, Category = "Sword|Weapon")
    void SetEquippedWeaponHidden(bool bNewHidden);

    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void SetActiveOrbitingAxe(AOrbitMovement* NewOrbitingAxe);

    UFUNCTION(BlueprintPure, Category = "Weapon")
    UMeshComponent* GetActiveAxeMesh() const;

protected:
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    // Replicated boolean controlling hand weapon visibility across all clients
    UPROPERTY(ReplicatedUsing = OnRep_IsWeaponHidden)
    bool bIsWeaponHidden = false;

    UFUNCTION()
    void OnRep_IsWeaponHidden();

    UPROPERTY(ReplicatedUsing = OnRep_ActiveOrbitingAxe, BlueprintReadOnly, Category = "Sword|Weapon")
    TObjectPtr<AOrbitMovement> ActiveOrbitingAxe{};

    UFUNCTION()
    void OnRep_ActiveOrbitingAxe();

    /**
     * Play montage functions
     */
    void PlayAttackMontage();

    UFUNCTION(BlueprintCallable)
    FName GetAttackSection() const;

    void PlayEquipMontage(const FName& SectionName);

    UFUNCTION(BlueprintCallable)
    void SetWeaponCollisionEnabled(ECollisionEnabled::Type CollisionEnabled);

    UFUNCTION(BlueprintCallable)
    void AttackEnd();

    UFUNCTION(BlueprintCallable)
    bool CanAttack();

    UFUNCTION(BlueprintCallable)
    bool CanDisArm();

    UFUNCTION(BlueprintCallable)
    bool CanArm();

    UFUNCTION(BlueprintCallable)
    void Disarm();

    UFUNCTION(BlueprintCallable)
    void Arm();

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
