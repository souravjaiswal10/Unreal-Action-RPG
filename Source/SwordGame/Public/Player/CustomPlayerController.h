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


/**
 * 
 */
UCLASS()
class SWORDGAME_API ACustomPlayerController : public APlayerController
{
	GENERATED_BODY()
	
protected:
    virtual void SetupInputComponent() override;

    
    /**
     * Callbacks for input
     */
    void Jump();
    void StopJumping();
    void Move(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);
    void EKeyPressed();

    void Primary();
    void Secondary();
    void Tertiary();
    void Aura();
    void TeleportTo();
    void ActivateAbility(const FGameplayTag& AbilityTag) const;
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
    void SetOverlappingItem();
};
