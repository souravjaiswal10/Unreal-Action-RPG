# GA_TeleportTo

**Asset type:** Abilities  
**Asset path:** `/Game/SwordGame/AbilitySystem/Abilities/PlayerAbilities/GA_TeleportTo`  
**Direct parent:** `GASGameplayAbility`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `GA_TeleportTo` and its visible editor-side structure.

Direct parent class: `GASGameplayAbility`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **1 graph(s)** and **47 graph node(s)** in this Blueprint.

- When `ActivateAbility` fires, the observed execution path is: Commits the ability (including configured cost/cooldown handling) → Branches execution based on a condition.
- On the **True** path: Casts an object to a specific class before using class-specific functionality.
- From **then**: Branches execution based on a condition.
- From **then**: Applies a Gameplay Effect → Changes the Actor's location or performs a teleport operation → Branches execution based on a condition.
- On the **True** path, execution continues to `Set CurrentIndex`.
- From **then**: Calls `PrintString` → Ends the Gameplay Ability.
- From **else**: Ends the Gameplay Ability.
- On the **False** path: Calls `PrintString` → Ends the Gameplay Ability.
- From **CastFailed**: Calls `PrintString`.
- On the **False** path: Ends the Gameplay Ability.
- The `OnEndAbility` event is the Gameplay Ability termination entry point. No outgoing execution connection was detected by the exporter.

**Observed gameplay/engine operations:**

- Commits the ability (including configured cost/cooldown handling).
- Branches execution based on a condition.
- Ends the Gameplay Ability.
- Calls `PrintString`.
- Casts an object to a specific class before using class-specific functionality.
- Changes the Actor's location or performs a teleport operation.
- Calls `GetOwningActorFromActorInfo`.
- Calls `GetAvatarActorFromActorInfo`.
- Calls `GetAbilitySystemComponentFromActorInfo`.
- Applies a Gameplay Effect.
- Calls `Get Actor Transform`.
- Calls `Attach Actor To Component`.
- Calls `GetAbilityLevel`.
- Calls `To Float (Integer)`.
- Calls `% (Integer)`.
- Calls `To String (Integer)`.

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
| **Ability Tags** | `<Struct 'GameplayTagContainer' (0x000001D6A67CC4E0) {gameplay_tags: ((TagName="Tags.Abilities.Effects.TeleportTo"))}>` |
| **Cancel Abilities With Tag** | `None` |
| **Block Abilities With Tag** | `<Struct 'GameplayTagContainer' (0x000001D6A67CC620) {gameplay_tags: ((TagName="Tags.Abilities.Primary"),(TagName="Tags.Abilities.Secondary"),(TagName="Tags.Abilities.Tertiary"))}>` |
| **Activation Owned Tags** | `None` |
| **Activation Required Tags** | `None` |
| **Activation Blocked Tags** | `<Struct 'GameplayTagContainer' (0x000001D6A67CC680) {gameplay_tags: ((TagName="Tags.Abilities.Death"),(TagName="Tags.Abilities.Primary"),(TagName="Tags.Abilities.Secondary"),(TagName="Tags.Abilities.Tertiary"))}>` |
| **Source Required Tags** | `None` |
| **Source Blocked Tags** | `None` |
| **Target Required Tags** | `None` |
| **Target Blocked Tags** | `None` |
| **Cost Gameplay Effect Class** | `GE_Cost_TeleportTo_C` |
| **Cooldown Gameplay Effect Class** | `GE_Cooldown_TeleportTo_C` |
| **Instancing Policy** | `<GameplayAbilityInstancingPolicy.INSTANCED_PER_EXECUTION: 2>` |
| **Net Execution Policy** | `<GameplayAbilityNetExecutionPolicy.SERVER_ONLY: 3>` |
| **Net Security Policy** | `<GameplayAbilityNetSecurityPolicy.CLIENT_OR_SERVER: 0>` |
| **Replication Policy** | `<GameplayAbilityReplicationPolicy.REPLICATE_NO: 0>` |

## 5. Graphs and Behaviour

### EventGraph

- **Nodes inspected:** 47
- **Event entry points:** `ActivateAbility`, `OnEndAbility`

**Observed flow:**

- When `ActivateAbility` fires, the observed execution path is: Commits the ability (including configured cost/cooldown handling) → Branches execution based on a condition.
- On the **True** path: Casts an object to a specific class before using class-specific functionality.
- From **then**: Branches execution based on a condition.
- From **then**: Applies a Gameplay Effect → Changes the Actor's location or performs a teleport operation → Branches execution based on a condition.
- On the **True** path, execution continues to `Set CurrentIndex`.
- From **then**: Calls `PrintString` → Ends the Gameplay Ability.
- From **else**: Ends the Gameplay Ability.
- On the **False** path: Calls `PrintString` → Ends the Gameplay Ability.
- From **CastFailed**: Calls `PrintString`.
- On the **False** path: Ends the Gameplay Ability.
- The `OnEndAbility` event is the Gameplay Ability termination entry point. No outgoing execution connection was detected by the exporter.

**Recognised operations:**

- Commits the ability (including configured cost/cooldown handling).
- Branches execution based on a condition.
- Ends the Gameplay Ability.
- Calls `PrintString`.
- Casts an object to a specific class before using class-specific functionality.
- Changes the Actor's location or performs a teleport operation.
- Calls `GetOwningActorFromActorInfo`.
- Calls `GetAvatarActorFromActorInfo`.
- Calls `GetAbilitySystemComponentFromActorInfo`.
- Applies a Gameplay Effect.
- Calls `Get Actor Transform`.
- Calls `Attach Actor To Component`.
- Calls `GetAbilityLevel`.
- Calls `To Float (Integer)`.
- Calls `% (Integer)`.
- Calls `To String (Integer)`.

## 6. Gameplay Ability Notes

The settings above are read from the generated class default object. They describe configured Gameplay Ability properties; they do not by themselves explain the complete activation flow.

## 7. Asset Relationships

### Dependencies

- [GE_Cooldown_TeleportTo](../../../../Effects/AbilitySystem/GameplayEffects/Player/GE_Cooldown_TeleportTo.md) — `/Game/SwordGame/AbilitySystem/GameplayEffects/Player/GE_Cooldown_TeleportTo`
- [GE_Cost_TeleportTo](../../../../Effects/AbilitySystem/GameplayEffects/Player/GE_Cost_TeleportTo.md) — `/Game/SwordGame/AbilitySystem/GameplayEffects/Player/GE_Cost_TeleportTo`
- [GE_TeleportTo](../../../../Effects/AbilitySystem/GameplayEffects/Player/GE_TeleportTo.md) — `/Game/SwordGame/AbilitySystem/GameplayEffects/Player/GE_TeleportTo`
- [BP_TeleportPoint](../../../../Blueprints/Blueprints/TargetPoints/BP_TeleportPoint.md) — `/Game/SwordGame/Blueprints/TargetPoints/BP_TeleportPoint`
- [BP_PlayerState](../../../../Characters/Player/BP_PlayerState.md) — `/Game/SwordGame/Player/BP_PlayerState`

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
