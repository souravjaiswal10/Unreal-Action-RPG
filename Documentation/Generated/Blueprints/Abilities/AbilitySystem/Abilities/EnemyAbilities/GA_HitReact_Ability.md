# GA_HitReact_Ability

**Asset type:** Abilities  
**Asset path:** `/Game/SwordGame/AbilitySystem/Abilities/EnemyAbilities/GA_HitReact_Ability`  
**Direct parent:** `HitReactAbility`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `GA_HitReact_Ability` and its visible editor-side structure.

Direct parent class: `HitReactAbility`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **2 graph(s)** and **34 graph node(s)** in this Blueprint.

- The `PrintDebug` function graph contains this observed execution flow: Calls `PrintString`.
- When `ActivateAbility` fires, the observed execution path is: Branches execution based on a condition → Calls `PrintDebug` → Casts an object to a specific class before using class-specific functionality.
- From **then**: Calls `GetCurrentWeaponTrace` → Handles a hit event.
- From **then_0**: Handles a hit event → Calls `PrintString`.
- From **then_1**: Plays an animation montage and waits for its completion or interruption → Calls `MontageJumpToSection`.
- From **CastFailed**: Calls `PrintString`.
- The `OnEndAbility` event is the Gameplay Ability termination entry point. No outgoing execution connection was detected by the exporter.

**Observed gameplay/engine operations:**

- Calls `PrintString`.
- Calls `GetDisplayName`.
- Calls `PrintDebug`.
- Handles a hit event.
- Calls `To String (Name)`.
- Plays an animation montage and waits for its completion or interruption.
- Calls `MontageJumpToSection`.
- Casts an object to a specific class before using class-specific functionality.
- Branches execution based on a condition.
- Calls `GetAbilitySystemComponentFromActorInfo`.
- Calls `HasMatchingGameplayTag`.
- Calls `GetCurrentWeaponTrace`.

## 3. Blueprint Structure

### Implemented Events

- `K2_ActivateAbility` — The main function that defines what an ability does.  -Child classes will want to override this  -This function graph should call CommitAbility  -This function graph should call EndAbility   Latent/async actions are ok in this graph. Note that Commit and EndAbility calling requirements speak to the K2_ActivateAbility graph.  In C++, the call to K2_ActivateAbility() may return without CommitAbility or EndAbility having been called. But it is expected that this  will only occur when latent/async actions are pending. When K2_ActivateAbility logically finishes, then we will expect Commit/End to have been called.
- `K2_OnEndAbility` — Blueprint event, will be called if an ability ends normally or abnormally

### Implemented Functions

- `PrintDebug`

### Event Dispatchers

- *No Blueprint event dispatchers reported.*

### Blueprint-Added Components

- *No Blueprint-added Simple Construction Script components were returned.*

### Blueprint Variables

- *No custom Blueprint variables reported.*

## 4. Gameplay Ability System Configuration

| Setting | Reported value |
| :--- | :--- |
| **Ability Tags** | `<Struct 'GameplayTagContainer' (0x000001D5D9E769E0) {gameplay_tags: ((TagName="Tags.Abilities.ActivateOnGiven"),(TagName="Tags.Abilities.Enemy.HitReact"))}>` |
| **Cancel Abilities With Tag** | `None` |
| **Block Abilities With Tag** | `None` |
| **Activation Owned Tags** | `None` |
| **Activation Required Tags** | `None` |
| **Activation Blocked Tags** | `None` |
| **Source Required Tags** | `None` |
| **Source Blocked Tags** | `None` |
| **Target Required Tags** | `None` |
| **Target Blocked Tags** | `None` |
| **Instancing Policy** | `<GameplayAbilityInstancingPolicy.INSTANCED_PER_ACTOR: 1>` |
| **Net Execution Policy** | `<GameplayAbilityNetExecutionPolicy.SERVER_INITIATED: 2>` |
| **Net Security Policy** | `<GameplayAbilityNetSecurityPolicy.CLIENT_OR_SERVER: 0>` |
| **Replication Policy** | `<GameplayAbilityReplicationPolicy.REPLICATE_NO: 0>` |

## 5. Graphs and Behaviour

### PrintDebug

- **Nodes inspected:** 6

**Observed flow:**

- The `PrintDebug` function graph contains this observed execution flow: Calls `PrintString`.

**Recognised operations:**

- Calls `PrintString`.
- Calls `GetDisplayName`.

### EventGraph

- **Nodes inspected:** 28
- **Event entry points:** `ActivateAbility`, `OnEndAbility`

**Observed flow:**

- When `ActivateAbility` fires, the observed execution path is: Branches execution based on a condition → Calls `PrintDebug` → Casts an object to a specific class before using class-specific functionality.
- From **then**: Calls `GetCurrentWeaponTrace` → Handles a hit event.
- From **then_0**: Handles a hit event → Calls `PrintString`.
- From **then_1**: Plays an animation montage and waits for its completion or interruption → Calls `MontageJumpToSection`.
- From **CastFailed**: Calls `PrintString`.
- The `OnEndAbility` event is the Gameplay Ability termination entry point. No outgoing execution connection was detected by the exporter.

**Recognised operations:**

- Calls `PrintDebug`.
- Handles a hit event.
- Calls `PrintString`.
- Calls `To String (Name)`.
- Plays an animation montage and waits for its completion or interruption.
- Calls `MontageJumpToSection`.
- Casts an object to a specific class before using class-specific functionality.
- Branches execution based on a condition.
- Calls `GetAbilitySystemComponentFromActorInfo`.
- Calls `HasMatchingGameplayTag`.
- Calls `GetCurrentWeaponTrace`.

**Blueprint graph comments:**

- Debug Hit Direction
- Cached Hit Direction
- Play Montage and Jump to correct section

## 6. Gameplay Ability Notes

The settings above are read from the generated class default object. They describe configured Gameplay Ability properties; they do not by themselves explain the complete activation flow.

## 7. Asset Relationships

### Dependencies

- *None detected within the scanned project path.*

### Referencers

- [GA_HitReact_Ability_Melee](HitReact/GA_HitReact_Ability_Melee.md) — `/Game/SwordGame/AbilitySystem/Abilities/EnemyAbilities/HitReact/GA_HitReact_Ability_Melee`
- [GA_HitReact_Ability_Mutant](HitReact/GA_HitReact_Ability_Mutant.md) — `/Game/SwordGame/AbilitySystem/Abilities/EnemyAbilities/HitReact/GA_HitReact_Ability_Mutant`
- [GA_HitReact_Ability_Paladin](HitReact/GA_HitReact_Ability_Paladin.md) — `/Game/SwordGame/AbilitySystem/Abilities/EnemyAbilities/HitReact/GA_HitReact_Ability_Paladin`
- [GA_HitReact_Ability_Ranged](HitReact/GA_HitReact_Ability_Ranged.md) — `/Game/SwordGame/AbilitySystem/Abilities/EnemyAbilities/HitReact/GA_HitReact_Ability_Ranged`
- [GA_HitReact_Ability_Vampire](HitReact/GA_HitReact_Ability_Vampire.md) — `/Game/SwordGame/AbilitySystem/Abilities/EnemyAbilities/HitReact/GA_HitReact_Ability_Vampire`
- [GA_HitReact_Ability_Warrok](HitReact/GA_HitReact_Ability_Warrok.md) — `/Game/SwordGame/AbilitySystem/Abilities/EnemyAbilities/HitReact/GA_HitReact_Ability_Warrok`
- [BP_Base_Enemy](../../../../Characters/Blueprints/Characters/Enemies/BP_Base_Enemy.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Base_Enemy`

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
