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

/**
 * Shared character base for Ability System access, attributes, death, and respawn behavior.
 */
UCLASS()
class SWORDGAME_API ABaseCharacter : public ACharacter, public IAbilitySystemInterface {
	GENERATED_BODY()

public:
	/** Configures shared character defaults and camera collision behavior. */
	ABaseCharacter();

	/** Registers replicated character state. */
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	/** Returns this character's Ability System Component, if provided by a subclass. */
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	/** Returns this character's attribute set, or null when a subclass has none. */
	virtual UAttributeSet* GetAttributeSet() const { return nullptr; }

	/** Performs base cleanup when the character is destroyed. */
	virtual void Destroyed() override;

    UPROPERTY(BlueprintAssignable)
    FASCInitialized OnASCInitialized;

    /** Returns whether this character is currently alive. */
    bool IsAlive() const { return bAlive; }

    /** Updates the replicated alive state. */
    void SetAlive(bool bAliveStatus) { bAlive = bAliveStatus; }

    /** Marks the character alive again after respawn. */
    UFUNCTION(BlueprintCallable, Category = "Sword|Death")
    virtual void HandleRespawn();

    /** Applies the configured reset effect to this character's attributes. */
    UFUNCTION(BlueprintCallable, Category = "Sword|Attributes")
    void ResetAttributes();

    /** Blueprint hook for setting the motion-warp target. */
    UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
    void SetWarpTarget();

    /** Blueprint hook for rotating toward the specified actor. */
    UFUNCTION(BlueprintImplementableEvent)
    void RotateToTarget(AActor* RotateTarget);

    UPROPERTY(EditAnywhere, Category = "Sword|AI")
    float SearchRange{5000.f};

protected:
    /** Grants abilities configured for this character. */
    void GiveStartupAbilities();

    /** Applies the configured initial attribute effect. */
    void InitializeAttributes() const;

    /** Starts death handling when health reaches zero or less. */
    void OnHealthChanged(const FOnAttributeChangeData& AttributeChangeData);

    /** Marks the character dead; subclasses can add death-specific behavior. */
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
