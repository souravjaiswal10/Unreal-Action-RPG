// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Projectile.generated.h"

class UProjectileMovementComponent;
class UGameplayEffect;

UCLASS()
class SWORDGAME_API AProjectile : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AProjectile();
    virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sword|Damage", meta = (ExposeOnSpawn, ClampMin = "0.0"))
    float Damage{-25.f};

    UFUNCTION(BlueprintImplementableEvent, Category = "Sword|Projectile")
    void SpawnImpactEffects();

private:
    UPROPERTY(VisibleAnywhere, Category = "Sword|Projectile")
    TObjectPtr<UProjectileMovementComponent> ProjectileMovement{};

    UPROPERTY(EditDefaultsOnly, Category = "Sword|Damage")
    TSubclassOf<UGameplayEffect> DamageEffect{};

};
