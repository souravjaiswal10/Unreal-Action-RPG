# GA_Aura_PowerUp

**Asset type:** Abilities  
**Asset path:** `/Game/SwordGame/AbilitySystem/Abilities/PlayerAbilities/GA_Aura_PowerUp`  
**Direct parent:** `GA_ActivateAura_C`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `GA_Aura_PowerUp` and its visible editor-side structure.

Blueprint child of `GA_ActivateAura_C` (parent asset: `/Game/SwordGame/AbilitySystem/Abilities/GA_ActivateAura`).

Parent Blueprint documentation: [GA_ActivateAura](../GA_ActivateAura.md)

## 2. Implementation Summary

The exporter found **1 graph(s)** and **8 graph node(s)** in this Blueprint.

- When `ActivateAbility` fires, execution is forwarded to the inherited `ActivateAbility` implementation. The event parameter `then` into `execute` is also passed to the parent call.
- When `OnEndAbility` fires, execution is forwarded to the inherited `OnEndAbility` implementation. The event parameter `then` into `execute`, `bWasCancelled` is also passed to the parent call.

**Observed gameplay/engine operations:**

- Calls the inherited parent implementation of `ActivateAbility`.
- Calls the inherited parent implementation of `OnEndAbility`.
- Calls `GetAvatarActorFromActorInfo`.
- Calls `GetAbilitySystemComponent`.
- Casts an object to a specific class before using class-specific functionality.
- Calls `AddToAbilityLevel`.

## 3. Blueprint Structure

### Implemented Events

- `K2_ActivateAbility` — The main function that defines what an ability does.  -Child classes will want to override this  -This function graph should call CommitAbility  -This function graph should call EndAbility   Latent/async actions are ok in this graph. Note that Commit and EndAbility calling requirements speak to the K2_ActivateAbility graph.  In C++, the call to K2_ActivateAbility() may return without CommitAbility or EndAbility having been called. But it is expected that this  will only occur when latent/async actions are pending. When K2_ActivateAbility logically finishes, then we will expect Commit/End to have been called.
- `K2_OnEndAbility` — Blueprint event, will be called if an ability ends normally or abnormally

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
| **Ability Tags** | `<Struct 'GameplayTagContainer' (0x000001D69F267DE0) {gameplay_tags: ((TagName="Tags.Abilities.Effects.PowerUp"))}>` |
| **Cancel Abilities With Tag** | `None` |
| **Block Abilities With Tag** | `<Struct 'GameplayTagContainer' (0x000001D69F267F20) {gameplay_tags: ((TagName="Tags.Abilities.Secondary"),(TagName="Tags.Abilities.Tertiary"),(TagName="Tags.Abilities.Effects.TeleportTo"))}>` |
| **Activation Owned Tags** | `None` |
| **Activation Required Tags** | `None` |
| **Activation Blocked Tags** | `<Struct 'GameplayTagContainer' (0x000001D69F267F80) {gameplay_tags: ((TagName="Tags.Abilities.Death"),(TagName="Tags.Abilities.Secondary"),(TagName="Tags.Abilities.Tertiary"),(TagName="Tags.Abilities.Effects.TeleportTo"))}>` |
| **Source Required Tags** | `None` |
| **Source Blocked Tags** | `None` |
| **Target Required Tags** | `None` |
| **Target Blocked Tags** | `None` |
| **Cooldown Gameplay Effect Class** | `GE_Cooldown_Effects_C` |
| **Instancing Policy** | `<GameplayAbilityInstancingPolicy.INSTANCED_PER_ACTOR: 1>` |
| **Net Execution Policy** | `<GameplayAbilityNetExecutionPolicy.LOCAL_PREDICTED: 0>` |
| **Net Security Policy** | `<GameplayAbilityNetSecurityPolicy.CLIENT_OR_SERVER: 0>` |
| **Replication Policy** | `<GameplayAbilityReplicationPolicy.REPLICATE_NO: 0>` |

## 5. Graphs and Behaviour

### EventGraph

- **Nodes inspected:** 8
- **Event entry points:** `ActivateAbility`, `OnEndAbility`

**Observed flow:**

- When `ActivateAbility` fires, execution is forwarded to the inherited `ActivateAbility` implementation. The event parameter `then` into `execute` is also passed to the parent call.
- When `OnEndAbility` fires, execution is forwarded to the inherited `OnEndAbility` implementation. The event parameter `then` into `execute`, `bWasCancelled` is also passed to the parent call.

**Recognised operations:**

- Calls the inherited parent implementation of `ActivateAbility`.
- Calls the inherited parent implementation of `OnEndAbility`.
- Calls `GetAvatarActorFromActorInfo`.
- Calls `GetAbilitySystemComponent`.
- Casts an object to a specific class before using class-specific functionality.
- Calls `AddToAbilityLevel`.

## 6. Gameplay Ability Notes

The settings above are read from the generated class default object. They describe configured Gameplay Ability properties; they do not by themselves explain the complete activation flow.

## 7. Asset Relationships

### Dependencies

- [GA_ActivateAura](../GA_ActivateAura.md) — `/Game/SwordGame/AbilitySystem/Abilities/GA_ActivateAura`
- [GA_Primary](GA_Primary.md) — `/Game/SwordGame/AbilitySystem/Abilities/PlayerAbilities/GA_Primary`
- [GE_Aura_PowerUp](../../../../Effects/AbilitySystem/GameplayEffects/Player/GE_Aura_PowerUp.md) — `/Game/SwordGame/AbilitySystem/GameplayEffects/Player/GE_Aura_PowerUp`
- `/Game/SwordGame/Blueprints/Characters/Animations/AnimMontages/AM_PowerUp`

### Referencers

- [BP_PlayerCharacter](../../../../Characters/Blueprints/Characters/BP_PlayerCharacter.md) — `/Game/SwordGame/Blueprints/Characters/BP_PlayerCharacter`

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
