// Fill out your copyright notice in the Description page of Project Settings.

#include "Character/EnemyCharacter.h"

#include "AbilitySystem/CustomAbilitySystemComponent.h"
#include "AbilitySystem/GASAttributeSet.h"
#include "AbilitySystemBlueprintLibrary.h"

#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameplayTags/Tags.h"
#include "Items/Treasures/Treasures.h"
#include "Items/Weapons/Weapon.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Navigation/PathFollowingComponent.h"
#include "Net/UnrealNetwork.h"
#include "Perception/PawnSensingComponent.h"
#include "SwordGame/DebugMacros.h"

AEnemyCharacter::AEnemyCharacter() {
    PrimaryActorTick.bCanEverTick = true;

    AbilitySystemComponent = CreateDefaultSubobject<UCustomAbilitySystemComponent>("AbilitySystemComponent");
    AbilitySystemComponent->SetIsReplicated(true);
    AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
    AttributeSet = CreateDefaultSubobject<UGASAttributeSet>("AttributeSet");

    /*GetMesh()->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
    GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility, ECollisionResponse::ECR_Block);
    GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera, ECollisionResponse::ECR_Ignore);
    GetMesh()->SetGenerateOverlapEvents(true);
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera, ECollisionResponse::ECR_Ignore);*/
    // Added to fix the issue of the player being able to shoot through the enemy's mesh
    // GetCapsuleComponent()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Block);

    GetCharacterMovement()->bOrientRotationToMovement = true;
    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    PawnSensing = CreateDefaultSubobject<UPawnSensingComponent>(TEXT("PawnSensing"));
    PawnSensing->SightRadius = 4000.f;
    PawnSensing->SetPeripheralVisionAngle(45.f);
}

void AEnemyCharacter::Tick(float DeltaTime) {
    Super::Tick(DeltaTime);

    if (EnemyState > EEnemyState::EES_Patrolling) {
        // CheckCombatTarget();
    } else {
        // CheckPatrolTarget();
    }
}

void AEnemyCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const {
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(ThisClass, bIsBeingLaunched);
}

UAbilitySystemComponent* AEnemyCharacter::GetAbilitySystemComponent() const {
    return AbilitySystemComponent;
}

UAttributeSet* AEnemyCharacter::GetAttributeSet() const {
    return AttributeSet;
}

void AEnemyCharacter::Destroyed() {
    Super::Destroyed();

    if (IsValid(EquippedWeapon)) {
        EquippedWeapon->Destroy();
    }

    if (IsValid(GEngine)) {
        GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, FString::Printf(TEXT("%s Destroying The Enemy Character!"), *GetName()));
    }
}

void AEnemyCharacter::GetHit(const FVector& ImpactPoint) {
    DRAW_SPHERE_COLOR(ImpactPoint, FColor::Orange);

    DirectionalHitReact(ImpactPoint);
}

void AEnemyCharacter::DirectionalHitReact(const FVector& ImpactPoint) {
    const FVector Forward{GetActorForwardVector()};
    // Lower Impact Point to the Enemy's Actor Location Z
    const FVector ImpactLowered(ImpactPoint.X, ImpactPoint.Y, GetActorLocation().Z);
    const FVector ToHit{(ImpactLowered - GetActorLocation()).GetSafeNormal()};

    // Forward * ToHit = |Forward||ToHit| * cos(theta)
    // |Forward| = 1, |ToHit| = 1, so Forward * ToHit = cos(theta)
    const double CosTheta = FVector::DotProduct(Forward, ToHit);
    // Take the inverse cosine (arc-cosine) of cos(theta) to get theta
    double Theta{FMath::Acos(CosTheta)};
    // convert from radians to degrees
    Theta = FMath::RadiansToDegrees(Theta);

    // if CrossProduct points down, Theta should be negative
    const FVector CrossProduct{FVector::CrossProduct(Forward, ToHit)};
    if (CrossProduct.Z < 0) {
        Theta *= -1.f;
    }

    FName Section("Back");

    if (Theta >= -45.f && Theta < 45.f) {
        Section = FName("Front");
    } else if (Theta >= -135.f && Theta < -45.f) {
        Section = FName("Left");
    } else if (Theta >= 45.f && Theta < 135.f) {
        Section = FName("Right");
    }

    // Now handled from Hit react GA.
    // PlayHitReactMontage(Section);

    UKismetSystemLibrary::DrawDebugArrow(this, GetActorLocation(), GetActorLocation() + CrossProduct * 100.f, 5.f, FColor::Blue, 5.f);

    if (GEngine) {
        GEngine->AddOnScreenDebugMessage(1, 5.f, FColor::Green, FString::Printf(TEXT("Theta: %f"), Theta));
        GEngine->AddOnScreenDebugMessage(1, 5.f, FColor::Green, FString::Printf(TEXT("Hit Direction: %s"), *Section.ToString()));
    }
    UKismetSystemLibrary::DrawDebugArrow(this, GetActorLocation(), GetActorLocation() + Forward * 60.f, 5.f, FColor::Red, 5.f);
    UKismetSystemLibrary::DrawDebugArrow(this, GetActorLocation(), GetActorLocation() + ToHit * 60.f, 5.f, FColor::Green, 5.f);
}

void AEnemyCharacter::StopMovementUntilLanded() {
    bIsBeingLaunched = true;
    TObjectPtr<AAIController> AIController{GetController<AAIController>()};
    if (!IsValid(AIController))
        return;
    AIController->StopMovement();
    if (!LandedDelegate.IsAlreadyBound(this, &ThisClass::EnableMovementOnLanded)) {
        LandedDelegate.AddDynamic(this, &ThisClass::EnableMovementOnLanded);
    }
}

void AEnemyCharacter::PatrolTimerFinished() {
    MoveToTarget(PatrolTarget);
}

void AEnemyCharacter::CheckPatrolTarget() {
    if (InTargetRange(PatrolTarget, PatrolRadius)) {
        PatrolTarget = ChoosePatrolTarget();
        const float WaitTime = FMath::RandRange(WaitMin, WaitMax);
        GetWorldTimerManager().SetTimer(PatrolTimer, this, &AEnemyCharacter::PatrolTimerFinished, WaitTime);
    }
}

void AEnemyCharacter::CheckCombatTarget() {
    if (!InTargetRange(CombatTarget, SearchRange)) {
        CombatTarget = nullptr;

        EnemyState = EEnemyState::EES_Patrolling;
        GetCharacterMovement()->MaxWalkSpeed = 125.f;
        MoveToTarget(PatrolTarget);
        UE_LOG(LogTemp, Warning, TEXT("Lose Interest"));
    } else if (!InTargetRange(CombatTarget, AttackRadius) && EnemyState != EEnemyState::EES_Chasing) {
        // Outside attack range, chase character
        EnemyState = EEnemyState::EES_Chasing;
        GetCharacterMovement()->MaxWalkSpeed = 300.f;
        MoveToTarget(CombatTarget);
        UE_LOG(LogTemp, Warning, TEXT("Chase Player"));
    } else if (InTargetRange(CombatTarget, AttackRadius) && EnemyState != EEnemyState::EES_Attacking) {
        // Inside attack range, attack character
        EnemyState = EEnemyState::EES_Attacking;
        // TODO: Attack montage
        UE_LOG(LogTemp, Warning, TEXT("Attack"));
    }
}

void AEnemyCharacter::BeginPlay() {
    Super::BeginPlay();

    if (!IsValid(GetAbilitySystemComponent()))
        return;

    GetAbilitySystemComponent()->InitAbilityActorInfo(this, this);

    if (!HasAuthority())
        return;

    GiveStartupAbilities();
    InitializeAttributes();

    TObjectPtr<UGASAttributeSet> GASAttributeSet{Cast<UGASAttributeSet>(GetAttributeSet())};
    if (!IsValid(GASAttributeSet))
        return;

    GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(GASAttributeSet->GetHealthAttribute()).AddUObject(this, &ThisClass::OnHealthChanged);

    TObjectPtr<UWorld> World{GetWorld()};
    if (IsValid(World)) {
        TObjectPtr<AWeapon> DefaultWeapon{World->SpawnActor<AWeapon>(WeaponClass)};
        if (IsValid(DefaultWeapon)) {
            DefaultWeapon->Equip(GetMesh(), FName("RightHandSocket"));
            EquippedWeapon = DefaultWeapon;
        }
    }

    EnemyController = Cast<AAIController>(GetController());
    MoveToTarget(PatrolTarget);

    if (PawnSensing) {
        PawnSensing->OnSeePawn.AddDynamic(this, &AEnemyCharacter::PawnSeen);
    }
}

void AEnemyCharacter::PlayHitReactMontage(const FName& SectionName) {
    TObjectPtr<UAnimInstance> AnimInstance{GetMesh()->GetAnimInstance()};
    if (AnimInstance && HitReactMontage) {
        AnimInstance->Montage_Play(HitReactMontage);
        AnimInstance->Montage_JumpToSection(SectionName, HitReactMontage);
    }
}

void AEnemyCharacter::HandleDeath() {
    Super::HandleDeath();

    TObjectPtr<AAIController> AIController{GetController<AAIController>()};
    if (!IsValid(AIController))
        return;
    AIController->StopMovement();
    SetLifeSpan(5.f);

    TObjectPtr<UWorld> World{GetWorld()};
    if (IsValid(World) && TreasureClasses.Num() > 0) {
        FVector Location{GetActorLocation()};
        Location.Z += 75.f;
        const int32 Selection{FMath::RandRange(0, TreasureClasses.Num() - 1)};
        World->SpawnActor<ATreasures>(TreasureClasses[Selection], Location, GetActorRotation());
    }
}

bool AEnemyCharacter::InTargetRange(AActor* Target, double Radius) {
    if (!IsValid(Target))
        return false;
    const double DistanceToTarget = (Target->GetActorLocation() - GetActorLocation()).Size();
    DRAW_SPHERE_SingleFrame(GetActorLocation());
    DRAW_SPHERE_SingleFrame(Target->GetActorLocation());
    return DistanceToTarget <= Radius;
}

void AEnemyCharacter::MoveToTarget(AActor* Target) {
    if (!IsValid(EnemyController) || !IsValid(Target))
        return;
    FAIMoveRequest MoveRequest;
    MoveRequest.SetGoalActor(Target);
    MoveRequest.SetAcceptanceRadius(15.f);
    EnemyController->MoveTo(MoveRequest);
}

AActor* AEnemyCharacter::ChoosePatrolTarget() {
    TArray<AActor*> ValidTargets;
    for (AActor* Target : PatrolTargets) {
        if (Target != PatrolTarget) {
            ValidTargets.AddUnique(Target);
        }
    }

    const int32 NumPatrolTargets = ValidTargets.Num();
    if (NumPatrolTargets > 0) {
        const int32 TargetSelection = FMath::RandRange(0, NumPatrolTargets - 1);
        return ValidTargets[TargetSelection];
    }
    return nullptr;
}

void AEnemyCharacter::EnableMovementOnLanded(const FHitResult& Hit) {
    bIsBeingLaunched = false;
    UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(this, Tags::Events::Enemy::AttackEnd, FGameplayEventData());
    LandedDelegate.RemoveAll(this);
}

void AEnemyCharacter::PawnSeen(APawn* SeenPawn) {
    /*if (EnemyState == EEnemyState::EES_Chasing)
        return;
    if (SeenPawn->ActorHasTag(SwordCharacterTags::Player)) {
        GetWorldTimerManager().ClearTimer(PatrolTimer);
        GetCharacterMovement()->MaxWalkSpeed = 300.f;
        CombatTarget = SeenPawn;
        if (EnemyState != EEnemyState::EES_Attacking) {
            EnemyState = EEnemyState::EES_Chasing;
            MoveToTarget(CombatTarget);
            UE_LOG(LogTemp, Warning, TEXT("Pawn Seen, Chase Player"));
        }
    }*/
    CombatTarget = SeenPawn;
}
