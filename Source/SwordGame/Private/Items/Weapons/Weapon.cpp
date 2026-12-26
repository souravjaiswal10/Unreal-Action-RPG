// Fill out your copyright notice in the Description page of Project Settings.

#include "Items/Weapons/Weapon.h"

#include "AbilitySystemComponent.h"
#include "Blueprint/UserWidget.h"
#include "Character/PlayerCharacter.h"
#include "Components/BoxComponent.h"
#include "GameplayTags/Tags.h"
#include "Kismet/KismetSystemLibrary.h"
#include "NiagaraComponent.h"
#include "Utils/GASBlueprintFunctionLibrary.h"

AWeapon::AWeapon() {
    WeaponBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Weapon Box"));
    WeaponBox->SetupAttachment(GetRootComponent());

    WeaponBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    // Set the collision response to overlap all channels to detect overlaps with other actors
    WeaponBox->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Overlap);
    // Set the collision response to ignore the pawn channel to avoid the weapon colliding with the player character
    WeaponBox->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Ignore);

    BoxTraceStart = CreateDefaultSubobject<USceneComponent>(TEXT("Box Trace Start"));
    BoxTraceStart->SetupAttachment(GetRootComponent());

    BoxTraceEnd = CreateDefaultSubobject<USceneComponent>(TEXT("Box Trace End"));
    BoxTraceEnd->SetupAttachment(GetRootComponent());

    WeaponAuraComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("Weapon Aura"));
    WeaponAuraComponent->SetupAttachment(GetRootComponent());
}

void AWeapon::Equip(USceneComponent* InParent, FName InSocketName) {
    AttachMeshToSocket(InParent, InSocketName);
    ItemState = EItemState::EIS_Equipped;
}

void AWeapon::AttachMeshToSocket(USceneComponent* InParent, const FName& InSocketName) {
    FAttachmentTransformRules TransformRules(EAttachmentRule::SnapToTarget, true);
    ItemMesh->AttachToComponent(InParent, TransformRules, InSocketName);
}

void AWeapon::SetWeaponOwner(AActor* AvatarActor) {
    WeaponOwner = AvatarActor;
}

void AWeapon::BeginPlay() {
    Super::BeginPlay();

    WeaponBox->OnComponentBeginOverlap.AddDynamic(this, &AWeapon::OnBoxOverlap);
}

void AWeapon::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult) {
    Super::OnSphereOverlap(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);

    TObjectPtr<APawn> OverlappingPawn{Cast<APawn>(OtherActor)};
    if (!OverlappingPawn || !OverlappingPawn->IsLocallyControlled()) {
        return;
    }

    if (ItemState != EItemState::EIS_Equipped) {
        if (!PickupWidgetInstance && PickupWidgetClass) {
            if (TObjectPtr<APlayerController> PlayerController{Cast<APlayerController>(OverlappingPawn->GetController())}) {
                PickupWidgetInstance = CreateWidget<UUserWidget>(PlayerController, PickupWidgetClass);
            }
        }

        if (PickupWidgetInstance && !PickupWidgetInstance->IsInViewport()) {
            PickupWidgetInstance->AddToViewport();
        }
    }
}

void AWeapon::OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex) {
    Super::OnSphereEndOverlap(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex);

    TObjectPtr<APawn> OverlappingPawn{Cast<APawn>(OtherActor)};
    if (OverlappingPawn && OverlappingPawn->IsLocallyControlled()) {
        if (ItemState == EItemState::EIS_Equipped) {
            if (PickupWidgetInstance && PickupWidgetInstance->IsInViewport()) {
                PickupWidgetInstance->RemoveFromParent();
            }
        }
    }
}

void AWeapon::OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
    const FHitResult& SweepResult) {
    // UE_LOG(LogTemp, Warning, TEXT("Start: %hs"), __FUNCTION__);

    const FVector Start{BoxTraceStart->GetComponentLocation()};
    const FVector End{BoxTraceEnd->GetComponentLocation()};

    // [TODO] Remove this if required.
    TArray<AActor*> ActorsToIgnore{};
    ActorsToIgnore.Add(this);

    // Avoid multiple hits on the same actor during a single swing by adding them to the IgnoreActors array.
    for (AActor* Actor : IgnoreActors) {
        ActorsToIgnore.AddUnique(Actor);
    }

    TriggerWeaponBoxTraceEvent();
    // UE_LOG(LogTemp, Warning, TEXT("End: %s"), TEXT(__FUNCTION__));
}

void AWeapon::TriggerWeaponBoxTraceEvent() {
    // 2. Safely fetch the Ability System Component
    TObjectPtr<UAbilitySystemComponent> ASC{UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetWeaponOwner())};
    if (ASC) {
        // 3. Prepare the event data payload
        PayloadForHitReact.Instigator = GetWeaponOwner(); // Who caused it
        PayloadForHitReact.OptionalObject = this;         // Pass the weapon instance itself!

        CurrentWeaponTrace.Start = BoxTraceStart->GetComponentLocation();
        CurrentWeaponTrace.End = BoxTraceEnd->GetComponentLocation();
        CurrentWeaponTrace.WeaponOwner = GetWeaponOwner();

        // 4. Send the event using a specific Gameplay Tag
        // FGameplayTag EventTag{Tags::Events::Player::Combat::PrimaryAttackEnd};

        // This broadcasts the event directly into the ASC framework
        // ASC->HandleGameplayEvent(EventTag, &PayloadForHitReact);
    }
}
