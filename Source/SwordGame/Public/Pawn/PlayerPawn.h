// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "PlayerPawn.generated.h"

class UCapsuleComponent;
class USkeletalMeshComponent;

/** Basic pawn with a capsule root and an attached skeletal mesh. */
UCLASS()
class SWORDGAME_API APlayerPawn : public APawn
{
	GENERATED_BODY()

public:
	/** Creates the capsule root and attaches the skeletal mesh. */
	APlayerPawn();

protected:
	/** Initializes the pawn when it enters play. */
	virtual void BeginPlay() override;

public:	
	/** Updates the pawn each frame. */
	virtual void Tick(float DeltaTime) override;

	/** Binds pawn input actions; currently no actions are added here. */
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UCapsuleComponent> Capsule{};

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<USkeletalMeshComponent> PlayerMesh{};

};
