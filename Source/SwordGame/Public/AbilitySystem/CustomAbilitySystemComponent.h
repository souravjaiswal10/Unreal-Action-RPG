// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AbilitySystemComponent.h"
#include "CoreMinimal.h"
#include "CustomAbilitySystemComponent.generated.h"

/**
 *
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class SWORDGAME_API UCustomAbilitySystemComponent : public UAbilitySystemComponent {
    GENERATED_BODY()
public:
    virtual void OnGiveAbility(FGameplayAbilitySpec& AbilitySpec) override;
    virtual void OnRep_ActivateAbilities() override;

    UFUNCTION(BlueprintCallable, Category = "Sword|Abilities")
    void SetAbilityLevel(TSubclassOf<UGameplayAbility> AbilityClass, int32 Level);

    UFUNCTION(BlueprintCallable, Category = "Sword|Abilities")
    void AddToAbilityLevel(TSubclassOf<UGameplayAbility> AbilityClass, int32 Level = 1);

private:
    void HandleAutoActivatedAbility(const FGameplayAbilitySpec& AbilitySpec);
};
