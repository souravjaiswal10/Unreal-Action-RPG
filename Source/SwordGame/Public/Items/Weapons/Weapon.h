// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AbilitySystemComponent.h"
#include "CoreMinimal.h"
#include "Items/Item.h"

#include "Weapon.generated.h"

class UBoxComponent;
class UNiagaraComponent;
struct FGameplayEventData;

USTRUCT(BlueprintType)
struct FWeaponTrace {
    GENERATED_BODY()
    FVector Start;
    FVector End;
    FVector ImpactPoint;
    AActor* WeaponOwner;
};

/**
 *
 */
UCLASS()
class SWORDGAME_API AWeapon : public AItem {
    GENERATED_BODY()

public:
    AWeapon();
    void Equip(USceneComponent* InParent, FName InSocketName);

    void AttachMeshToSocket(USceneComponent* InParent, const FName& InSocketName);

    FORCEINLINE UBoxComponent* GetWeaponBox() const { return WeaponBox; }

    FORCEINLINE TArray<AActor*> GetIgnoreActors() { return MoveTemp(IgnoreActors); }

    void SetWeaponOwner(AActor* AvatarActor);

    AActor* GetWeaponOwner() const { return WeaponOwner; }

    UFUNCTION(BlueprintCallable)
    FVector GetImpactPoint() const { return ImpactPoint; }

    UFUNCTION(BlueprintCallable)
    UStaticMeshComponent* GetItemMesh() const { return ItemMesh; }

    UFUNCTION(BlueprintCallable)
    FWeaponTrace GetCurrentWeaponTrace() const { return CurrentWeaponTrace; }

    USceneComponent* GetBoxTraceStart() const { return BoxTraceStart; }

    UFUNCTION(BlueprintImplementableEvent)
    void CreateFields(const FVector& FieldLocation) const;

    UFUNCTION(BlueprintCallable, Category = "Effects")
    void SetAuraActive(bool bIsActive);

protected:
    virtual void BeginPlay() override;

    virtual void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
        bool bFromSweep, const FHitResult& SweepResult) override;
    virtual void OnSphereEndOverlap(
        UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex) override;

    UFUNCTION()
    void OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

private:
    void TriggerWeaponBoxTraceEvent();

    UPROPERTY(VisibleAnywhere, Category = "Sword|Weapon|Properties")
    TObjectPtr<UBoxComponent> WeaponBox{};

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<USceneComponent> BoxTraceStart{};

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<USceneComponent> BoxTraceEnd{};

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sword|Weapon|Effects", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<UNiagaraComponent> WeaponAuraComponent{};

    TArray<AActor*> IgnoreActors{};

    FVector ImpactPoint{};

    AActor* WeaponOwner{};

    FGameplayEventData PayloadForHitReact{};

    FWeaponTrace CurrentWeaponTrace{};
};
