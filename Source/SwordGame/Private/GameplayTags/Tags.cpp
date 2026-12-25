// Fill out your copyright notice in the Description page of Project Settings.


#include "GameplayTags/Tags.h"

namespace Tags {
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(None, "Tags.None", "Tag for no tag")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(EndOfPlay, "Tags.EndOfPlay", "Tag for the end of play event")
	namespace Abilities {
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(ActivateOnGiven, "Tags.Abilities.ActivateOnGiven", "Tag for Abilities that should activate immediately once given.")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Death, "Tags.Abilities.Death", "Tag for Abilities that should activate when the character dies.")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Primary, "Tags.Abilities.Primary", "Tag for the Primary Ability")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Secondary, "Tags.Abilities.Secondary", "Tag for the Secondary Ability")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Tertiary, "Tags.Abilities.Tertiary", "Tag for the Tertiary Ability")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Aura, "Tags.Abilities.Aura", "Tag for the Aura Ability")
        UE_DEFINE_GAMEPLAY_TAG_COMMENT(WeaponEquip, "Tags.Abilities.WeaponEquip", "Tag for the WeaponEquip Ability")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(BlockHitReact, "Tags.Abilities.BlockHitReact", "Tag for the Block Hit React")

	namespace Enemy {
        UE_DEFINE_GAMEPLAY_TAG_COMMENT(HitReact, "Tags.Abilities.Enemy.HitReact", "Tag for the Hit React Ability")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attack, "Tags.Abilities.Enemy.Attack", "Tag for the Attack Ability")
        }
	namespace Effects {
        UE_DEFINE_GAMEPLAY_TAG_COMMENT(Heal, "Tags.Abilities.Effects.Heal", "Tag for the Heal Ability")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Magic, "Tags.Abilities.Effects.Magic", "Tag for the Magic Ability")
        UE_DEFINE_GAMEPLAY_TAG_COMMENT(PowerUp, "Tags.Abilities.Effects.PowerUp", "Tag for the PowerUp Ability")
        UE_DEFINE_GAMEPLAY_TAG_COMMENT(TeleportTo, "Tags.Abilities.Effects.TeleportTo", "Tag for the Teleport To Ability")
        }
	}

	namespace SetByCaller {
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Projectile, "Tags.SetByCaller.Projectile", "Tag for the Projectile Damage Effect")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(MeleeAttack, "Tags.SetByCaller.MeleeAttack", "Tag for the Melee Attack Damage Effect")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(PaladinAttack, "Tags.SetByCaller.PaladinAttack", "Tag for the Paladin Attack Damage Effect")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(MutantAttack, "Tags.SetByCaller.MutantAttack", "Tag for the Mutant Attack Damage Effect")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(WarrokAttack, "Tags.SetByCaller.WarrokAttack", "Tag for the Warrok Attack Damage Effect")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(VampireAttack, "Tags.SetByCaller.VampireAttack", "Tag for the Vampire Attack Damage Effect")

		namespace Player {
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(Secondary, "Tags.SetByCaller.Player.Secondary", "Tag for the Secondary Damage Effect caused by Player")
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(Tertiary, "Tags.SetByCaller.Player.Tertiary", "Tag for the Tertiary Damage Effect caused by Player")
		}
    }

	namespace Events {

    namespace Player {
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Equip, "Tags.Events.Player.Equip", "Tag for the Equip Event")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Unequip, "Tags.Events.Player.Unequip", "Tag for the Unequip Event")
        UE_DEFINE_GAMEPLAY_TAG_COMMENT(HitReact, "Tags.Events.Player.HitReact", "Tag for the Player HitReact Event")
        UE_DEFINE_GAMEPLAY_TAG_COMMENT(Death, "Tags.Events.Player.Death", "Tag for the Player Death Event")
		namespace Combat {
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(PrimaryAttackEnd, "Tags.Events.Player.Combat.PrimaryAttackEnd", "Tag for the Primary Attack End Event")
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(SecondaryAttack, "Tags.Events.Player.Combat.SecondaryAttack", "Tag for the Secondary Attack End Event")
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(TertiaryAttack, "Tags.Events.Player.Combat.TertiaryAttack", "Tag for the Tertiary Attack End Event")
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(HitReactEnd, "Tags.Events.Player.Combat.HitReactEnd", "Tag for the Hit React End Event")
		} // namespace Combat
    } // namespace Player

    namespace Enemy {
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(HitReact, "Tags.Events.Enemy.HitReact", "Tag for the Hit React Event")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(AttackEnd, "Tags.Events.Enemy.AttackEnd", "Tag for the Attack End Event")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(MeleeTraceHit, "Tags.Events.Enemy.MeleeTraceHit", "Tag for the Melee Trace Hit Event")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(PaladinTraceHit, "Tags.Events.Enemy.PaladinTraceHit", "Tag for the Paladin Trace Hit Event")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(MutantTraceHit, "Tags.Events.Enemy.MutantTraceHit", "Tag for the Mutant Trace Hit Event")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(WarrokTraceHit, "Tags.Events.Enemy.WarrokTraceHit", "Tag for the Warrok Trace Hit Event")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(VampireTraceHit, "Tags.Events.Enemy.VampireTraceHit", "Tag for the Vampire Trace Hit Event")
    } // namespace Enemy

    namespace Status {
        UE_DEFINE_GAMEPLAY_TAG_COMMENT(Dead, "Tags.Events.Status.Dead", "Tag for the Dead Event")
    } // namespace Status

    } // namespace Events

	namespace Cooldowns {
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Secondary, "Tags.Cooldowns.Secondary", "Tag for the Secondary Cooldown")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Tertiary, "Tags.Cooldowns.Tertiary", "Tag for the Tertiary Cooldown")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Effects, "Tags.Cooldowns.Effects", "Tag for the Effects Cooldown")
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(TeleportTo, "Tags.Cooldowns.TeleportTo", "Tag for the TeleportTo Cooldown")
    } // namespace Cooldowns
} // namespace Tags
