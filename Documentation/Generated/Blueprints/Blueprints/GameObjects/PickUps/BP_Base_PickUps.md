# BP_Base_PickUps

**Asset type:** Blueprints  
**Asset path:** `/Game/SwordGame/GameObjects/PickUps/BP_Base_PickUps`  
**Direct parent:** `PickUps`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `BP_Base_PickUps` and its visible editor-side structure.

Direct parent class: `PickUps`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **2 graph(s)** and **24 graph node(s)** in this Blueprint.

- The `Construction Script` function graph has an explicit function entry point.
- When `ActorBeginOverlap` fires, the observed execution path is: Casts an object to a specific class before using class-specific functionality → Branches execution based on a condition → Calls `SpawnEmitterAtLocation` → Calls `AddToViewport` → Calls `TryActivateAbilitiesByTag` → Destroys an Actor.

**Observed gameplay/engine operations:**

- Calls `GetAbilitySystemComponent`.
- Calls `SpawnEmitterAtLocation`.
- Calls `Get Actor Location`.
- Destroys an Actor.
- Calls `TryActivateAbilitiesByTag`.
- Calls `MakeGameplayTagContainerFromTag`.
- Calls `MakeLiteralGameplayTag`.
- Casts an object to a specific class before using class-specific functionality.
- Calls `IsPlayerControlled`.
- Branches execution based on a condition.
- Calls `IsLocallyControlled`.
- Calls `GetController`.
- Calls `AddToViewport`.

## 3. Blueprint Structure

### Implemented Events

- `ReceiveActorBeginOverlap` — Event when this actor overlaps another actor, for example a player walking into a trigger. For events when objects have a blocking collision, for example a player hitting a wall, see 'Hit' events. @note Components on both this and the other Actor must have bGenerateOverlapEvents set to true to generate overlap events.

### Implemented Functions

- `UserConstructionScript`

### Event Dispatchers

- *No Blueprint event dispatchers reported.*

### Blueprint-Added Components

- *No Blueprint-added Simple Construction Script components were returned.*

### Blueprint Variables

- *No custom Blueprint variables reported.*

## 5. Graphs and Behaviour

### UserConstructionScript

- **Nodes inspected:** 1

**Observed flow:**

- The `Construction Script` function graph has an explicit function entry point.

### EventGraph

- **Nodes inspected:** 23
- **Event entry points:** `ActorBeginOverlap`

**Observed flow:**

- When `ActorBeginOverlap` fires, the observed execution path is: Casts an object to a specific class before using class-specific functionality → Branches execution based on a condition → Calls `SpawnEmitterAtLocation` → Calls `AddToViewport` → Calls `TryActivateAbilitiesByTag` → Destroys an Actor.

**Recognised operations:**

- Calls `GetAbilitySystemComponent`.
- Calls `SpawnEmitterAtLocation`.
- Calls `Get Actor Location`.
- Destroys an Actor.
- Calls `TryActivateAbilitiesByTag`.
- Calls `MakeGameplayTagContainerFromTag`.
- Calls `MakeLiteralGameplayTag`.
- Casts an object to a specific class before using class-specific functionality.
- Calls `IsPlayerControlled`.
- Branches execution based on a condition.
- Calls `IsLocallyControlled`.
- Calls `GetController`.
- Calls `AddToViewport`.

## 6. Asset Relationships

### Dependencies

- [WBP_PickUp_Prompt](../../../UI/Blueprints/UI/WBP_PickUp_Prompt.md) — `/Game/SwordGame/Blueprints/UI/WBP_PickUp_Prompt`

### Referencers

- [BP_EndGame_PickUp](BP_EndGame_PickUp.md) — `/Game/SwordGame/GameObjects/PickUps/BP_EndGame_PickUp`
- [BP_Health_PickUp](BP_Health_PickUp.md) — `/Game/SwordGame/GameObjects/PickUps/BP_Health_PickUp`
- [BP_Mana_PickUp](BP_Mana_PickUp.md) — `/Game/SwordGame/GameObjects/PickUps/BP_Mana_PickUp`
- [BP_PowerUp_PickUp](BP_PowerUp_PickUp.md) — `/Game/SwordGame/GameObjects/PickUps/BP_PowerUp_PickUp`
- [BP_Teleport_PickUp](BP_Teleport_PickUp.md) — `/Game/SwordGame/GameObjects/PickUps/BP_Teleport_PickUp`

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
