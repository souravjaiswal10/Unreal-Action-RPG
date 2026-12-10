// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Character/CharacterStates.h"
#include "Item.generated.h"

class UStaticMeshComponent;
class USphereComponent;
class UNiagaraComponent;

enum class EItemState : uint8
{
    EIS_Hovering,
    EIS_Equipped
};

UCLASS()
class SWORDGAME_API AItem : public AActor {
    GENERATED_BODY()

public:
    // Sets default values for this actor's properties
    AItem();
    EItemState GetItemState() const { return ItemState; }
    
protected:
    // Called when the game starts or when spawned
    virtual void BeginPlay() override;
    // Called every frame
    virtual void Tick(float DeltaTime) override;

    UFUNCTION()
    virtual void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
        bool bFromSweep, const FHitResult& SweepResult);

    UFUNCTION()
    virtual void OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UStaticMeshComponent> ItemMesh{};

    EItemState ItemState{EItemState::EIS_Hovering};

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sword|Sine Parameters")
    float Amplitude{0.25f};

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sword|Sine Parameters")
    float TimeConstant{5.f};

    UFUNCTION(BlueprintPure)
    float TransformedSin();

    UFUNCTION(BlueprintPure)
    float TransformedCos();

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
