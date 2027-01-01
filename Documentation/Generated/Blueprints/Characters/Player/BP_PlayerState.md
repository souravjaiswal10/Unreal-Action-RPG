# BP_PlayerState

**Asset type:** Characters  
**Asset path:** `/Game/SwordGame/Player/BP_PlayerState`  
**Direct parent:** `GASPlayerState`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `BP_PlayerState` and its visible editor-side structure.

Direct parent class: `GASPlayerState`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **3 graph(s)** and **23 graph node(s)** in this Blueprint.

- The `Construction Script` function graph has an explicit function entry point.
- The `SortTeleportTargets` function graph contains this observed execution flow: Changes the Actor's location or performs a teleport operation.
- From **Completed**: Changes the Actor's location or performs a teleport operation.
- When `BeginPlay` fires, the observed execution path is: Calls `GetAllActorsOfClass` → Branches execution based on a condition.
- On the **True** path: Changes the Actor's location or performs a teleport operation.
- On the **False** path: Calls `PrintString`.
- The `Tick` event is the per-frame update entry point. No outgoing execution connection was detected by the exporter.

**Observed gameplay/engine operations:**

- Changes the Actor's location or performs a teleport operation.
- Calls `GetAllActorsOfClass`.
- Branches execution based on a condition.
- Calls `PrintString`.

## 3. Blueprint Structure

### Implemented Events

- `ReceiveBeginPlay` — Event when play begins for this actor.
- `ReceiveTick` — Event called every frame, if ticking is enabled

### Implemented Functions

- `SortTeleportTargets`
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

### SortTeleportTargets

- **Nodes inspected:** 12

**Observed flow:**

- The `SortTeleportTargets` function graph contains this observed execution flow: Changes the Actor's location or performs a teleport operation.
- From **Completed**: Changes the Actor's location or performs a teleport operation.

**Recognised operations:**

- Changes the Actor's location or performs a teleport operation.

### EventGraph

- **Nodes inspected:** 10
- **Event entry points:** `BeginPlay`, `Tick`

**Observed flow:**

- When `BeginPlay` fires, the observed execution path is: Calls `GetAllActorsOfClass` → Branches execution based on a condition.
- On the **True** path: Changes the Actor's location or performs a teleport operation.
- On the **False** path: Calls `PrintString`.
- The `Tick` event is the per-frame update entry point. No outgoing execution connection was detected by the exporter.

**Recognised operations:**

- Calls `GetAllActorsOfClass`.
- Changes the Actor's location or performs a teleport operation.
- Branches execution based on a condition.
- Calls `PrintString`.

## 6. Asset Relationships

### Dependencies

- [BP_TeleportPoint](../../Blueprints/Blueprints/TargetPoints/BP_TeleportPoint.md) — `/Game/SwordGame/Blueprints/TargetPoints/BP_TeleportPoint`

### Referencers

- [GA_TeleportTo](../../Abilities/AbilitySystem/Abilities/PlayerAbilities/GA_TeleportTo.md) — `/Game/SwordGame/AbilitySystem/Abilities/PlayerAbilities/GA_TeleportTo`
- [BP_GameMode](../../Blueprints/GameMode/BP_GameMode.md) — `/Game/SwordGame/GameMode/BP_GameMode`
- [BP_Game_Mode](../../Blueprints/GameMode/BP_Game_Mode.md) — `/Game/SwordGame/GameMode/BP_Game_Mode`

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
