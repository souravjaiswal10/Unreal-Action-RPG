// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Projectile.generated.h"

class UProjectileMovementComponent;
class UGameplayEffect;

/** Moving damage actor that applies a Gameplay Effect when it overlaps a living player. */
UCLASS()
class SWORDGAME_API AProjectile : public AActor
{
	GENERATED_BODY()
	
public:	
	/** Creates the projectile movement component. */
	AProjectile();

	/** Applies damage effects and impact visuals when the projectile hits a living player. */
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sword|Damage", meta = (ExposeOnSpawn, ClampMin = "0.0"))
    float Damage{-25.f};

    /** Blueprint hook for playing projectile impact effects. */
    UFUNCTION(BlueprintImplementableEvent, Category = "Sword|Projectile")
    void SpawnImpactEffects();

private:
    UPROPERTY(VisibleAnywhere, Category = "Sword|Projectile")
    TObjectPtr<UProjectileMovementComponent> ProjectileMovement{};

    UPROPERTY(EditDefaultsOnly, Category = "Sword|Damage")
    TSubclassOf<UGameplayEffect> DamageEffect{};

};
