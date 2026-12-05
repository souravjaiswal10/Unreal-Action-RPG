// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "CharacterStates.h"

#include "PlayerAnimInstance.generated.h"

class APlayerCharacter;
class UCharacterMovementComponent;

/**
 * 
 */
UCLASS()
class SWORDGAME_API UPlayerAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
public:
    virtual void NativeInitializeAnimation() override;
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
