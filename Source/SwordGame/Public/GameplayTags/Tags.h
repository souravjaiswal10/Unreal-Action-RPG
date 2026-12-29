// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

/** Native gameplay tag declarations grouped by ability, event, effect, and cooldown use. */
namespace Tags {
    UE_DECLARE_GAMEPLAY_TAG_EXTERN(None);
    UE_DECLARE_GAMEPLAY_TAG_EXTERN(EndOfPlay);

	namespace Abilities {
        UE_DECLARE_GAMEPLAY_TAG_EXTERN(ActivateOnGiven);
        UE_DECLARE_GAMEPLAY_TAG_EXTERN(Death);
	    UE_DECLARE_GAMEPLAY_TAG_EXTERN(Primary);
        UE_DECLARE_GAMEPLAY_TAG_EXTERN(Secondary);
        UE_DECLARE_GAMEPLAY_TAG_EXTERN(Tertiary);
        UE_DECLARE_GAMEPLAY_TAG_EXTERN(Aura);
        UE_DECLARE_GAMEPLAY_TAG_EXTERN(WeaponEquip);
        UE_DECLARE_GAMEPLAY_TAG_EXTERN(BlockHitReact);

        namespace Enemy {
            UE_DECLARE_GAMEPLAY_TAG_EXTERN(HitReact);
            UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attack);
        } // namespace Enemy
            namespace Effects {
            UE_DECLARE_GAMEPLAY_TAG_EXTERN(Heal);
            UE_DECLARE_GAMEPLAY_TAG_EXTERN(Magic);
            UE_DECLARE_GAMEPLAY_TAG_EXTERN(PowerUp);
            UE_DECLARE_GAMEPLAY_TAG_EXTERN(TeleportTo);
        }
	} // namespace Abilities

    namespace SetByCaller {
        UE_DECLARE_GAMEPLAY_TAG_EXTERN(Projectile);
        UE_DECLARE_GAMEPLAY_TAG_EXTERN(MeleeAttack);
        UE_DECLARE_GAMEPLAY_TAG_EXTERN(PaladinAttack);
        UE_DECLARE_GAMEPLAY_TAG_EXTERN(MutantAttack);
        UE_DECLARE_GAMEPLAY_TAG_EXTERN(WarrokAttack);
        UE_DECLARE_GAMEPLAY_TAG_EXTERN(VampireAttack);

    namespace Player {
        UE_DECLARE_GAMEPLAY_TAG_EXTERN(Secondary);
        UE_DECLARE_GAMEPLAY_TAG_EXTERN(Tertiary);
        }
    }

    namespace Events {

        namespace Player {
            UE_DECLARE_GAMEPLAY_TAG_EXTERN(Equip);
            UE_DECLARE_GAMEPLAY_TAG_EXTERN(Unequip);
            UE_DECLARE_GAMEPLAY_TAG_EXTERN(HitReact);
            UE_DECLARE_GAMEPLAY_TAG_EXTERN(Death);
            namespace Combat {
                UE_DECLARE_GAMEPLAY_TAG_EXTERN(PrimaryAttackEnd);
                UE_DECLARE_GAMEPLAY_TAG_EXTERN(SecondaryAttack);
                UE_DECLARE_GAMEPLAY_TAG_EXTERN(TertiaryAttack);
                UE_DECLARE_GAMEPLAY_TAG_EXTERN(HitReactEnd);
            } // namespace Combat
        } // namespace Player

        namespace Enemy {
            UE_DECLARE_GAMEPLAY_TAG_EXTERN(HitReact);
            UE_DECLARE_GAMEPLAY_TAG_EXTERN(AttackEnd);
            UE_DECLARE_GAMEPLAY_TAG_EXTERN(MeleeTraceHit);
            UE_DECLARE_GAMEPLAY_TAG_EXTERN(PaladinTraceHit);
            UE_DECLARE_GAMEPLAY_TAG_EXTERN(MutantTraceHit);
            UE_DECLARE_GAMEPLAY_TAG_EXTERN(WarrokTraceHit);
            UE_DECLARE_GAMEPLAY_TAG_EXTERN(VampireTraceHit);
        } // namespace Enemy

        namespace Status {
            UE_DECLARE_GAMEPLAY_TAG_EXTERN(Dead);
        } // namespace Status
    } // namespace Events

    namespace Cooldowns {
        UE_DECLARE_GAMEPLAY_TAG_EXTERN(Secondary);
        UE_DECLARE_GAMEPLAY_TAG_EXTERN(Tertiary);
        UE_DECLARE_GAMEPLAY_TAG_EXTERN(Effects);
        UE_DECLARE_GAMEPLAY_TAG_EXTERN(TeleportTo);
    } // namespace Cooldowns
} // namespace Tags
