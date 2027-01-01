# GCN_PowerUp_Aura

**Asset type:** VFX  
**Asset path:** `/Game/SwordGame/AbilitySystem/GameplayCues/GCN_PowerUp_Aura`  
**Direct parent:** `GCN_Base_Aura_C`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `GCN_PowerUp_Aura` and its visible editor-side structure.

Blueprint child of `GCN_Base_Aura_C` (parent asset: `/Game/SwordGame/AbilitySystem/GameplayCues/GCN_Base_Aura`).

Parent Blueprint documentation: [GCN_Base_Aura](GCN_Base_Aura.md)

## 2. Implementation Summary

The exporter found **3 graph(s)** and **11 graph node(s)** in this Blueprint.

- The `Construction Script` function graph contains this observed execution flow: Calls the inherited parent implementation of `Construction Script`.
- The `On Become Relevant` function graph contains this observed execution flow: Calls the inherited parent implementation of `On Become Relevant`.
- When `BeginPlay` fires, execution is forwarded to the inherited `BeginPlay` implementation. The event parameter `then` into `execute` is also passed to the parent call.
- When `ActorBeginOverlap` fires, execution is forwarded to the inherited `ActorBeginOverlap` implementation. The event parameter `then` into `execute`, `OtherActor` is also passed to the parent call.
- When `Tick` fires, execution is forwarded to the inherited `Tick` implementation. The event parameter `then` into `execute`, `DeltaSeconds` is also passed to the parent call.

**Observed gameplay/engine operations:**

- Calls the inherited parent implementation of `Construction Script`.
- Calls the inherited parent implementation of `On Become Relevant`.
- Calls the inherited parent implementation of `BeginPlay`.
- Calls the inherited parent implementation of `ActorBeginOverlap`.
- Calls the inherited parent implementation of `Tick`.

## 3. Blueprint Structure

### Implemented Events

- `ReceiveActorBeginOverlap` — Event when this actor overlaps another actor, for example a player walking into a trigger. For events when objects have a blocking collision, for example a player hitting a wall, see 'Hit' events. @note Components on both this and the other Actor must have bGenerateOverlapEvents set to true to generate overlap events.
- `ReceiveBeginPlay` — Event when play begins for this actor.
- `ReceiveTick` — Event called every frame, if ticking is enabled

### Implemented Functions

- `UserConstructionScript`
- `WhileActive`

### Event Dispatchers

- *No Blueprint event dispatchers reported.*

### Blueprint-Added Components

- *No Blueprint-added Simple Construction Script components were returned.*

### Blueprint Variables

- *No custom Blueprint variables reported.*

## 5. Graphs and Behaviour

### UserConstructionScript

- **Nodes inspected:** 2

**Observed flow:**

- The `Construction Script` function graph contains this observed execution flow: Calls the inherited parent implementation of `Construction Script`.

**Recognised operations:**

- Calls the inherited parent implementation of `Construction Script`.

### WhileActive

- **Nodes inspected:** 3

**Observed flow:**

- The `On Become Relevant` function graph contains this observed execution flow: Calls the inherited parent implementation of `On Become Relevant`.

**Recognised operations:**

- Calls the inherited parent implementation of `On Become Relevant`.

### EventGraph

- **Nodes inspected:** 6
- **Event entry points:** `BeginPlay`, `ActorBeginOverlap`, `Tick`

**Observed flow:**

- When `BeginPlay` fires, execution is forwarded to the inherited `BeginPlay` implementation. The event parameter `then` into `execute` is also passed to the parent call.
- When `ActorBeginOverlap` fires, execution is forwarded to the inherited `ActorBeginOverlap` implementation. The event parameter `then` into `execute`, `OtherActor` is also passed to the parent call.
- When `Tick` fires, execution is forwarded to the inherited `Tick` implementation. The event parameter `then` into `execute`, `DeltaSeconds` is also passed to the parent call.

**Recognised operations:**

- Calls the inherited parent implementation of `BeginPlay`.
- Calls the inherited parent implementation of `ActorBeginOverlap`.
- Calls the inherited parent implementation of `Tick`.

## 6. Asset Relationships

### Dependencies

- [GCN_Base_Aura](GCN_Base_Aura.md) — `/Game/SwordGame/AbilitySystem/GameplayCues/GCN_Base_Aura`
- `/Game/SwordGame/FX/VisualEffects/PowerUp/MI_Overlay_PowerUp`
- `/Game/SwordGame/FX/VisualEffects/PowerUp/NS_PowerUpRelease`

### Referencers

- *None detected within the scanned project path.*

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
