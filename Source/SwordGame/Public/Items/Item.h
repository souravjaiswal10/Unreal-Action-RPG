// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Character/CharacterStates.h"
#include "Item.generated.h"

class UStaticMeshComponent;
class USphereComponent;
class UNiagaraComponent;

/** Whether a collectible item is hovering in the world or equipped. */
enum class EItemState : uint8
{
    EIS_Hovering,
    EIS_Equipped
};

/** Base collectible actor with overlap detection and optional hovering visuals. */
UCLASS()
class SWORDGAME_API AItem : public AActor {
    GENERATED_BODY()

public:
    /** Creates the item mesh, overlap sphere, and attached effect component. */
    AItem();

    /** Returns whether the item is hovering or equipped. */
    EItemState GetItemState() const { return ItemState; }

protected:
    /** Binds overlap handlers for nearby players. */
    virtual void BeginPlay() override;

    /** Updates hover motion while the item is not equipped. */
    virtual void Tick(float DeltaTime) override;

    /** Records this item as the player's current overlapping pickup. */
    UFUNCTION()
    virtual void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
        bool bFromSweep, const FHitResult& SweepResult);

    /** Clears the player's overlapping item when they leave the pickup radius. */
    UFUNCTION()
    virtual void OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UStaticMeshComponent> ItemMesh{};

    EItemState ItemState{EItemState::EIS_Hovering};

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sword|Sine Parameters")
    float Amplitude{0.25f};

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sword|Sine Parameters")
    float TimeConstant{5.f};

    /** Returns the hover offset computed from the configured sine parameters. */
    UFUNCTION(BlueprintPure)
    float TransformedSin();

    /** Returns a cosine-based hover value for animation or placement. */
    UFUNCTION(BlueprintPure)
    float TransformedCos();

    /** Returns the arithmetic mean of two values. */
    template <typename T> T Avg(T First, T Second);

private:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
    float RunningTime;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<USphereComponent> Sphere{};

    UPROPERTY(EditAnywhere)
    TObjectPtr<UNiagaraComponent> EmbersEffect{};
};

template <typename T> inline T AItem::Avg(T First, T Second) {
    return (First + Second) / 2;
}
