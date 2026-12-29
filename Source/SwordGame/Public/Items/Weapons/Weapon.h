// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AbilitySystemComponent.h"
#include "CoreMinimal.h"
#include "Items/Item.h"

#include "Weapon.generated.h"

class UBoxComponent;
class UNiagaraComponent;
struct FGameplayEventData;

/** Start, end, impact, and owner data for the current weapon swing trace. */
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

/** Equippable item with melee hit-box, trace points, and pickup UI support. */
UCLASS()
class SWORDGAME_API AWeapon : public AItem {
    GENERATED_BODY()

public:
    /** Creates the weapon's collision box, trace points, and aura component. */
    AWeapon();

    DECLARE_DELEGATE_OneParam(FDelegateName, bool);

    /** Attaches the weapon to a socket and marks it as equipped. */
    void Equip(USceneComponent* InParent, FName InSocketName);

    /** Attaches the weapon mesh to a component socket using snap-to-target rules. */
    void AttachMeshToSocket(USceneComponent* InParent, const FName& InSocketName);

    /** Returns the weapon's melee overlap box. */
    FORCEINLINE UBoxComponent* GetWeaponBox() const { return WeaponBox; }

    /** Moves out the actors ignored by the current swing trace. */
    FORCEINLINE TArray<AActor*> GetIgnoreActors() { return MoveTemp(IgnoreActors); }

    /** Sets the character that owns and uses this weapon. */
    void SetWeaponOwner(AActor* AvatarActor);

    /** Returns the character currently owning this weapon. */
    AActor* GetWeaponOwner() const { return WeaponOwner; }

    /** Returns the weapon's static mesh. */
    UFUNCTION(BlueprintCallable)
    UStaticMeshComponent* GetItemMesh() const { return ItemMesh; }

    /** Returns mutable trace endpoints and impact data for the current swing. */
    UFUNCTION(BlueprintCallable)
    FWeaponTrace& GetCurrentWeaponTrace() { return CurrentWeaponTrace; }

    /** Returns the scene component used as the weapon trace start. */
    USceneComponent* GetBoxTraceStart() const { return BoxTraceStart; }

    /** Blueprint hook for creating effects at the weapon impact location. */
    UFUNCTION(BlueprintImplementableEvent)
    void CreateFields(const FVector& FieldLocation) const;

protected:
    /** Binds weapon hit-box overlap handling. */
    virtual void BeginPlay() override;

    /** Shows the pickup prompt to a local player who overlaps an unequipped weapon. */
    virtual void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
        bool bFromSweep, const FHitResult& SweepResult) override;

    /** Handles a local player's exit from the weapon pickup radius. */
    virtual void OnSphereEndOverlap(
        UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex) override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<UUserWidget> PickupWidgetClass{};

    UPROPERTY()
    TObjectPtr<UUserWidget> PickupWidgetInstance{};

    /** Captures hit-trace data when the weapon box overlaps another component. */
    UFUNCTION()
    void OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

private:
    /** Prepares the weapon trace payload for the owning Ability System. */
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
