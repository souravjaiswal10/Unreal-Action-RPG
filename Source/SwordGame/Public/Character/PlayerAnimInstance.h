// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "CharacterStates.h"

#include "PlayerAnimInstance.generated.h"

class APlayerCharacter;
class UCharacterMovementComponent;

/**
 * Feeds player movement and weapon state into the animation Blueprint each frame.
 */
UCLASS()
class SWORDGAME_API UPlayerAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
public:
    /** Caches the owning player and its movement component for animation updates. */
    virtual void NativeInitializeAnimation() override;

    /** Refreshes ground speed, falling state, and equipped weapon state. */
    virtual void NativeUpdateAnimation(float DeltaTime) override;

    UPROPERTY(BlueprintReadOnly)
    TObjectPtr<APlayerCharacter> PlayerCharacter{};

    UPROPERTY(BlueprintReadOnly, Category = "Sword|Movement")
    TObjectPtr<UCharacterMovementComponent> PlayerCharacterMovement{};

    UPROPERTY(BlueprintReadOnly, Category = "Sword|Movement")
    float GroundSpeed{0.f};

    UPROPERTY(BlueprintReadOnly, Category = "Sword|Movement")
    bool IsFalling;

    UPROPERTY(BlueprintReadOnly, Category = "Sword|Movement | Character State")
    ECharacterState CharacterState{ECharacterState::ECS_Unequipped};
};
