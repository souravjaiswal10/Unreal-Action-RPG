# GA_Death

**Asset type:** Abilities  
**Asset path:** `/Game/SwordGame/AbilitySystem/Abilities/GA_Death`  
**Direct parent:** `GASGameplayAbility`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `GA_Death` and its visible editor-side structure.

Direct parent class: `GASGameplayAbility`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **1 graph(s)** and **68 graph node(s)** in this Blueprint.

- When `ActivateAbility` fires, the observed execution path is: Plays an animation montage and waits for its completion or interruption.
- From **then**: Calls `MontageJumpToSection` → Applies a Gameplay Effect.
- From **OnCompleted**: Casts an object to a specific class before using class-specific functionality.
- From **then**: Branches execution based on a condition.
- On the **True** path: Calls `RespawnCharacter`.
- On the **False** path: Calls `SetLifeSpan` → Calls `Set Actor Hidden In Game`.
- From **CastFailed**: Calls `RespawnCharacter`.
- From **OnInterrupted**: Casts an object to a specific class before using class-specific functionality.
- From **OnCancelled**: Casts an object to a specific class before using class-specific functionality.

**Observed gameplay/engine operations:**

- Plays an animation montage and waits for its completion or interruption.
- Calls `GetAbilitySystemComponentFromActorInfo`.
- Calls `MakeOutgoingSpec`.
- Applies a Gameplay Effect.
- Calls `RemoveGameplayEffectFromOwnerWithGrantedTags`.
- Calls `HasAuthority`.
- Calls `GetAvatarActorFromActorInfo`.
- Casts an object to a specific class before using class-specific functionality.
- Calls `ResetAttributes`.
- Ends the Gameplay Ability.
- Calls `GetGameMode`.
- Calls `FindPlayerStart`.
- Calls `GetController`.
- Calls `Get Actor Location`.
- Changes the Actor's location or performs a teleport operation.
- Calls `HandleRespawn`.
- Calls `GetAnimInstance`.
- Calls `Montage_JumpToSection`.

## 3. Blueprint Structure

### Implemented Events

- `K2_ActivateAbility` — The main function that defines what an ability does.  -Child classes will want to override this  -This function graph should call CommitAbility  -This function graph should call EndAbility   Latent/async actions are ok in this graph. Note that Commit and EndAbility calling requirements speak to the K2_ActivateAbility graph.  In C++, the call to K2_ActivateAbility() may return without CommitAbility or EndAbility having been called. But it is expected that this  will only occur when latent/async actions are pending. When K2_ActivateAbility logically finishes, then we will expect Commit/End to have been called.
- `RespawnCharacter` — An event with customizable name and parameters.

### Implemented Functions

- *No implemented Blueprint function graphs reported by the editor API.*

### Event Dispatchers

- *No Blueprint event dispatchers reported.*

### Blueprint-Added Components

- *No Blueprint-added Simple Construction Script components were returned.*

### Blueprint Variables

- *No custom Blueprint variables reported.*

## 4. Gameplay Ability System Configuration

| Setting | Reported value |
| :--- | :--- |
| **Ability Tags** | `<Struct 'GameplayTagContainer' (0x000001D628D31EE0) {gameplay_tags: ((TagName="Tags.Abilities.Death"))}>` |
| **Cancel Abilities With Tag** | `<Struct 'GameplayTagContainer' (0x000001D628D32000) {gameplay_tags: ((TagName="Tags.Abilities.Effects.Heal"),(TagName="Tags.Abilities.Effects.Magic"),(TagName="Tags.Abilities.Effects.PowerUp"),(TagName="Tags.Abilities.Effects.TeleportTo"))}>` |
| **Block Abilities With Tag** | `None` |
| **Activation Owned Tags** | `None` |
| **Activation Required Tags** | `None` |
| **Activation Blocked Tags** | `None` |
| **Source Required Tags** | `None` |
| **Source Blocked Tags** | `None` |
| **Target Required Tags** | `None` |
| **Target Blocked Tags** | `None` |
| **Instancing Policy** | `<GameplayAbilityInstancingPolicy.INSTANCED_PER_ACTOR: 1>` |
| **Net Execution Policy** | `<GameplayAbilityNetExecutionPolicy.LOCAL_PREDICTED: 0>` |
| **Net Security Policy** | `<GameplayAbilityNetSecurityPolicy.CLIENT_OR_SERVER: 0>` |
| **Replication Policy** | `<GameplayAbilityReplicationPolicy.REPLICATE_NO: 0>` |

## 5. Graphs and Behaviour

### EventGraph

- **Nodes inspected:** 68
- **Event entry points:** `ActivateAbility`

**Observed flow:**

- When `ActivateAbility` fires, the observed execution path is: Plays an animation montage and waits for its completion or interruption.
- From **then**: Calls `MontageJumpToSection` → Applies a Gameplay Effect.
- From **OnCompleted**: Casts an object to a specific class before using class-specific functionality.
- From **then**: Branches execution based on a condition.
- On the **True** path: Calls `RespawnCharacter`.
- On the **False** path: Calls `SetLifeSpan` → Calls `Set Actor Hidden In Game`.
- From **CastFailed**: Calls `RespawnCharacter`.
- From **OnInterrupted**: Casts an object to a specific class before using class-specific functionality.
- From **OnCancelled**: Casts an object to a specific class before using class-specific functionality.

**Recognised operations:**

- Plays an animation montage and waits for its completion or interruption.
- Calls `GetAbilitySystemComponentFromActorInfo`.
- Calls `MakeOutgoingSpec`.
- Applies a Gameplay Effect.
- Calls `RemoveGameplayEffectFromOwnerWithGrantedTags`.
- Calls `HasAuthority`.
- Calls `GetAvatarActorFromActorInfo`.
- Casts an object to a specific class before using class-specific functionality.
- Calls `ResetAttributes`.
- Ends the Gameplay Ability.
- Calls `GetGameMode`.
- Calls `FindPlayerStart`.
- Calls `GetController`.
- Calls `Get Actor Location`.
- Changes the Actor's location or performs a teleport operation.
- Calls `HandleRespawn`.
- Calls `GetAnimInstance`.
- Calls `Montage_JumpToSection`.

**Blueprint graph comments:**

- Server Only
- Respawn Character
- Within this time frame the actor will destroy itself

## 6. Gameplay Ability Notes

The settings above are read from the generated class default object. They describe configured Gameplay Ability properties; they do not by themselves explain the complete activation flow.

## 7. Asset Relationships

### Dependencies

- [GE_Death](../../../Effects/AbilitySystem/GameplayEffects/GE_Death.md) — `/Game/SwordGame/AbilitySystem/GameplayEffects/GE_Death`
- [BP_Base_Enemy](../../../Characters/Blueprints/Characters/Enemies/BP_Base_Enemy.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Base_Enemy`
- [BP_TeleportPoint](../../../Blueprints/Blueprints/TargetPoints/BP_TeleportPoint.md) — `/Game/SwordGame/Blueprints/TargetPoints/BP_TeleportPoint`

### Referencers

- [GA_Death_Ability_Melee](EnemyAbilities/Death/GA_Death_Ability_Melee.md) — `/Game/SwordGame/AbilitySystem/Abilities/EnemyAbilities/Death/GA_Death_Ability_Melee`
- [GA_Death_Ability_Mutant](EnemyAbilities/Death/GA_Death_Ability_Mutant.md) — `/Game/SwordGame/AbilitySystem/Abilities/EnemyAbilities/Death/GA_Death_Ability_Mutant`
- [GA_Death_Ability_Paladin](EnemyAbilities/Death/GA_Death_Ability_Paladin.md) — `/Game/SwordGame/AbilitySystem/Abilities/EnemyAbilities/Death/GA_Death_Ability_Paladin`
- [GA_Death_Ability_Ranged](EnemyAbilities/Death/GA_Death_Ability_Ranged.md) — `/Game/SwordGame/AbilitySystem/Abilities/EnemyAbilities/Death/GA_Death_Ability_Ranged`
- [GA_Death_Ability_Vampire](EnemyAbilities/Death/GA_Death_Ability_Vampire.md) — `/Game/SwordGame/AbilitySystem/Abilities/EnemyAbilities/Death/GA_Death_Ability_Vampire`
- [GA_Death_Ability_Warrok](EnemyAbilities/Death/GA_Death_Ability_Warrok.md) — `/Game/SwordGame/AbilitySystem/Abilities/EnemyAbilities/Death/GA_Death_Ability_Warrok`
- [GA_Death_Player](PlayerAbilities/GA_Death_Player.md) — `/Game/SwordGame/AbilitySystem/Abilities/PlayerAbilities/GA_Death_Player`

*Relationship lists are restricted to `/Game/SwordGame`. References to assets outside this folder, including engine and third-party content, are intentionally omitted.*

---

## Developer Review Notes

This page is generated to provide an implementation inventory. Before using it as a definitive technical specification, review the Blueprint in Unreal Editor and add project-specific explanations for the following where applicable:

- What gameplay responsibility does this asset own?
- Which behaviour is inherited from a parent Blueprint or native C++ class?
- Which gameplay events, effects, tags, tasks, montages or VFX are important to its behaviour?
- What cleanup, cancellation or edge-case handling is implemented?
- Which implementation decisions were added or modified independently from the course material?

*The exporter does not infer designer intent, validate gameplay correctness, or prove that a referenced asset is exercised at runtime.*
