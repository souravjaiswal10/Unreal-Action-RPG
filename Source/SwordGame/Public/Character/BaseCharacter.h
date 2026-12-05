// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"

#include "AbilitySystemInterface.h"
#include "BaseCharacter.generated.h"


namespace SwordCharacterTags {
extern SWORDGAME_API const FName Player;
}

namespace WeaponTags {
extern SWORDGAME_API const FName AxeSocket;
extern SWORDGAME_API const FName SwordSocket;
extern SWORDGAME_API const FName SpineSocketSword;
extern SWORDGAME_API const FName SpineSocketAxe;
}

struct FOnAttributeChangeData;
class UGameplayAbility;
class UGameplayEffect;
class UAttributeSet;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FASCInitialized, UAbilitySystemComponent*, ASC, UAttributeSet*, AS);

UCLASS()
class SWORDGAME_API ABaseCharacter : public ACharacter, public IAbilitySystemInterface {
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ABaseCharacter();
    virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
    virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
    virtual UAttributeSet* GetAttributeSet() const { return nullptr; }
    virtual void Destroyed() override;

    UPROPERTY(BlueprintAssignable)
    FASCInitialized OnASCInitialized;

    bool IsAlive() const { return bAlive; }
    void SetAlive(bool bAliveStatus) { bAlive = bAliveStatus; }

    UFUNCTION(BlueprintCallable, Category = "Sword|Death")
    virtual void HandleRespawn();

    UFUNCTION(BlueprintCallable, Category = "Sword|Attributes")
    void ResetAttributes();

    UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
    void SetWarpTarget();

    UFUNCTION(BlueprintImplementableEvent)
    void RotateToTarget(AActor* RotateTarget);

    UPROPERTY(EditAnywhere, Category = "Sword|AI")
    float SearchRange{1000.f};

protected:
    void GiveStartupAbilities();
    void InitializeAttributes() const;
    void OnHealthChanged(const FOnAttributeChangeData& AttributeChangeData);
    virtual void HandleDeath();

private:
    UPROPERTY(EditDefaultsOnly, Category = "Sword|GAS|Abilities")
    TArray<TSubclassOf<UGameplayAbility>> StartupAbilities{};

    UPROPERTY(EditDefaultsOnly, Category = "Sword|GAS|Effects")
    TSubclassOf<UGameplayEffect> InitializeAttributesEffect{};

    UPROPERTY(EditDefaultsOnly, Category = "Sword|GAS|Effects")
    TSubclassOf<UGameplayEffect> ResetAttributesEffect{};

    UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess = "true"), Replicated)
    bool bAlive{true};
};
