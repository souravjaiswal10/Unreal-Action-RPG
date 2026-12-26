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

    UPROPERTY(BlueprintReadOnly)
    FVector Start{FVector::ZeroVector};

    UPROPERTY(BlueprintReadOnly)
    FVector End{FVector::ZeroVector};

    UPROPERTY(BlueprintReadOnly)
    FVector ImpactPoint{FVector::ZeroVector};

    UPROPERTY(BlueprintReadOnly)
    TObjectPtr<AActor> WeaponOwner{};
};

/**
 *
 */
UCLASS()
class SWORDGAME_API AWeapon : public AItem {
    GENERATED_BODY()

public:
    AWeapon();

    DECLARE_DELEGATE_OneParam(FDelegateName, bool);

    void Equip(USceneComponent* InParent, FName InSocketName);

    void AttachMeshToSocket(USceneComponent* InParent, const FName& InSocketName);

    FORCEINLINE UBoxComponent* GetWeaponBox() const { return WeaponBox; }

    FORCEINLINE TArray<AActor*> GetIgnoreActors() { return MoveTemp(IgnoreActors); }

    void SetWeaponOwner(AActor* AvatarActor);

    AActor* GetWeaponOwner() const { return WeaponOwner; }

    UFUNCTION(BlueprintCallable)
    UStaticMeshComponent* GetItemMesh() const { return ItemMesh; }

    UFUNCTION(BlueprintCallable)
    FWeaponTrace& GetCurrentWeaponTrace() { return CurrentWeaponTrace; }

    USceneComponent* GetBoxTraceStart() const { return BoxTraceStart; }

    UFUNCTION(BlueprintImplementableEvent)
    void CreateFields(const FVector& FieldLocation) const;

protected:
    virtual void BeginPlay() override;

    virtual void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
        bool bFromSweep, const FHitResult& SweepResult) override;
    virtual void OnSphereEndOverlap(
        UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex) override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<UUserWidget> PickupWidgetClass{};

    UPROPERTY()
    TObjectPtr<UUserWidget> PickupWidgetInstance{};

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

    AActor* WeaponOwner{};

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sword|Weapon|Payload", meta = (AllowPrivateAccess = "true"))
    FGameplayEventData PayloadForHitReact{};

    FWeaponTrace CurrentWeaponTrace{};

    FDelegateName OnSphereOverlapDelegate{};
};
