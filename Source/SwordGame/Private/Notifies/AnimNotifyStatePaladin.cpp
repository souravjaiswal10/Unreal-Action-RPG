// Fill out your copyright notice in the Description page of Project Settings.


#include "Notifies/AnimNotifyStatePaladin.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Character/PlayerCharacter.h"
#include "GameplayTags/Tags.h"
#include "Kismet/KismetMathLibrary.h"
#include "KismetTraceUtils.h"

void UAnimNotifyStatePaladin::NotifyTick(
    USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) {
    Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

    if (!IsValid(MeshComp))
        return;
    if (!IsValid(MeshComp->GetOwner()))
        return;

    TArray<FHitResult> Hits{PerformSphereTrace(MeshComp)};
    SendEventsToActors(MeshComp, Hits);
}

TArray<FHitResult> UAnimNotifyStatePaladin::PerformSphereTrace(USkeletalMeshComponent* MeshComp) const {
    TArray<FHitResult> OutHits;

    const FTransform SocketTransform{MeshComp->GetSocketTransform(SocketName)};
    const FVector Start{SocketTransform.GetLocation()};
    const FVector ExtendedSocketDirection{UKismetMathLibrary::GetForwardVector(SocketTransform.GetRotation().Rotator()) * SocketExtensionOffset};
    const FVector End{Start - ExtendedSocketDirection};
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(MeshComp->GetOwner());
    FCollisionResponseParams ResponseParams;
    ResponseParams.CollisionResponse.SetAllChannels(ECR_Ignore);
    ResponseParams.CollisionResponse.SetResponse(ECC_Pawn, ECR_Block);
    TObjectPtr<UWorld> World = GEngine->GetWorldFromContextObject(MeshComp, EGetWorldErrorMode::LogAndReturnNull);
    if (!IsValid(World))
        return OutHits;

    bool const bHit{World->SweepMultiByChannel(
        OutHits, Start, End, FQuat::Identity, ECC_Visibility, FCollisionShape::MakeSphere(SphereTraceRadius), Params, ResponseParams)};

    if (bDrawDebugs) {
        // DrawDebugSphereTraceMulti(World, Start, End, SphereTraceRadius, EDrawDebugTrace::ForDuration, bHit, OutHits, FColor::Green, FColor::Red, 5.f);
    }

    return OutHits;
}

void UAnimNotifyStatePaladin::SendEventsToActors(USkeletalMeshComponent* MeshComp, const TArray<FHitResult>& Hits) const {
    for (const FHitResult& Hit : Hits) {
        TObjectPtr<APlayerCharacter> PlayerCharacter = Cast<APlayerCharacter>(Hit.GetActor());
        if (!IsValid(PlayerCharacter))
            continue;
        if (!PlayerCharacter->IsAlive())
            continue;
        UAbilitySystemComponent* ASC = PlayerCharacter->GetAbilitySystemComponent();
        if (!IsValid(ASC))
            continue;

        FGameplayEffectContextHandle ContextHandle = ASC->MakeEffectContext();
        ContextHandle.AddHitResult(Hit);

        FGameplayEventData Payload;
        Payload.Target = PlayerCharacter;
        Payload.ContextHandle = ContextHandle;
        Payload.Instigator = MeshComp->GetOwner();

        UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(MeshComp->GetOwner(), Tags::Events::Enemy::PaladinTraceHit, Payload);
    }
}