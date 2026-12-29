// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OrbitMovement.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class URotatingMovementComponent;

/** Replicated axe actor that orbits its owner before destroying itself. */
UCLASS()
class SWORDGAME_API AOrbitMovement : public AActor
{
	GENERATED_BODY()
	
public:	
	/** Creates the replicated root, axe mesh, and self-rotation component. */
	AOrbitMovement();

	/** Returns the axe mesh component. */
	UFUNCTION(BlueprintPure, Category = "Components")
	UStaticMeshComponent* GetAxeMesh() const { return AxeMesh; }

	// Distance from the character's center (cm)
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Orbit Movement")
    float OrbitRadius{4000.f};

    // Revolution speed around the character (degrees per second)
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Orbit Movement")
    float OrbitSpeed{2*360.f};

    // Vertical offset from the character's root (so it orbits at chest/waist height)
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Orbit Movement")
    float HeightOffset{40.f};

    // Self-rotation speed around the axe's own axis (degrees per second)
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Orbit Movement")
    FRotator SelfSpinRate{FRotator(0.f, 1080.f, 0.f)};

    // Total degrees to revolve before finishing (e.g., 360.f = 1 full loop, 720.f = 2 loops)
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Orbit Movement")
    float TotalOrbitDegrees{2*360.f};

protected:
	/** Configures mesh spin and starts the orbit at the owner's facing angle. */
	virtual void BeginPlay() override;

	/** Advances the server-side orbit and destroys the axe after its configured rotation. */
	virtual void Tick(float DeltaTime) override;

private:
    UPROPERTY(VisibleAnywhere, Category = "Components")
    TObjectPtr<USphereComponent> RootSphere{};

    UPROPERTY(VisibleAnywhere, Category = "Components")
    TObjectPtr<UStaticMeshComponent> AxeMesh{};

    UPROPERTY(VisibleAnywhere, Category = "Components")
    TObjectPtr<URotatingMovementComponent> SelfRotatingMovement{};

    // Tracks current angle in degrees around the owner
    float CurrentAngle{0.f};
    float AccumulatedDegrees{0.f};
};
