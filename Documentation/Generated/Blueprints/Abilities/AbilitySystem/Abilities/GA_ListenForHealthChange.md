# GA_ListenForHealthChange

**Asset type:** Abilities  
**Asset path:** `/Game/SwordGame/AbilitySystem/Abilities/GA_ListenForHealthChange`  
**Direct parent:** `GASGameplayAbility`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `GA_ListenForHealthChange` and its visible editor-side structure.

Direct parent class: `GASGameplayAbility`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **1 graph(s)** and **13 graph node(s)** in this Blueprint.

- `ActivateAbility` is the Gameplay Ability activation entry point and connects to `ListenForAttributeChange`.
- From **OnAttributeChanged**: Branches execution based on a condition → Calls `TryActivateAbilitiesByTag`.
- When `OnEndAbility` fires, the observed execution path is: Calls `EndTask`.

**Observed gameplay/engine operations:**

- Calls `GetAbilitySystemComponentFromActorInfo`.
- Calls `EndTask`.
- Branches execution based on a condition.
- Calls `TryActivateAbilitiesByTag`.
- Calls `MakeLiteralGameplayTag`.
- Calls `MakeGameplayTagContainerFromTag`.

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
| **Ability Tags** | `<Struct 'GameplayTagContainer' (0x000001D298A5F4E0) {gameplay_tags: ((TagName="Tags.Abilities.ActivateOnGiven"))}>` |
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

### EventGraph

- **Nodes inspected:** 13
- **Event entry points:** `ActivateAbility`, `OnEndAbility`

**Observed flow:**

- `ActivateAbility` is the Gameplay Ability activation entry point and connects to `ListenForAttributeChange`.
- From **OnAttributeChanged**: Branches execution based on a condition → Calls `TryActivateAbilitiesByTag`.
- When `OnEndAbility` fires, the observed execution path is: Calls `EndTask`.

**Recognised operations:**

- Calls `GetAbilitySystemComponentFromActorInfo`.
- Calls `EndTask`.
- Branches execution based on a condition.
- Calls `TryActivateAbilitiesByTag`.
- Calls `MakeLiteralGameplayTag`.
- Calls `MakeGameplayTagContainerFromTag`.

## 6. Gameplay Ability Notes

The settings above are read from the generated class default object. They describe configured Gameplay Ability properties; they do not by themselves explain the complete activation flow.

## 7. Asset Relationships

### Dependencies

- *None detected within the scanned project path.*

### Referencers

- [BP_Enemy_Melee](../../../Characters/Blueprints/Characters/Enemies/BP_Enemy_Melee.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Enemy_Melee`
- [BP_Enemy_Mutant](../../../Characters/Blueprints/Characters/Enemies/BP_Enemy_Mutant.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Enemy_Mutant`
- [BP_Enemy_Paladin](../../../Characters/Blueprints/Characters/Enemies/BP_Enemy_Paladin.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Enemy_Paladin`
- [BP_Enemy_Vampire](../../../Characters/Blueprints/Characters/Enemies/BP_Enemy_Vampire.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Enemy_Vampire`
- [BP_Enemy_Warrok](../../../Characters/Blueprints/Characters/Enemies/BP_Enemy_Warrok.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Enemy_Warrok`
- [BP_Enemy_ranged](../../../Characters/Blueprints/Characters/Enemies/BP_Enemy_ranged.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Enemy_ranged`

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
