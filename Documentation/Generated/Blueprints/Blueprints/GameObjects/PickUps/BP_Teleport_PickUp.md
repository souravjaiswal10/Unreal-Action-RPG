# BP_Teleport_PickUp

**Asset type:** Blueprints  
**Asset path:** `/Game/SwordGame/GameObjects/PickUps/BP_Teleport_PickUp`  
**Direct parent:** `BP_Base_PickUps_C`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `BP_Teleport_PickUp` and its visible editor-side structure.

Blueprint child of `BP_Base_PickUps_C` (parent asset: `/Game/SwordGame/GameObjects/PickUps/BP_Base_PickUps`).

Parent Blueprint documentation: [BP_Base_PickUps](BP_Base_PickUps.md)

## 2. Implementation Summary

The exporter found **2 graph(s)** and **6 graph node(s)** in this Blueprint.

- The `Construction Script` function graph contains this observed execution flow: Calls the inherited parent implementation of `Construction Script`.
- The `BeginPlay` event is the Actor initialization entry point. No outgoing execution connection was detected by the exporter.
- When `ActorBeginOverlap` fires, execution is forwarded to the inherited `ActorBeginOverlap` implementation. The event parameter `then` into `execute`, `OtherActor` is also passed to the parent call.
- The `Tick` event is the per-frame update entry point. No outgoing execution connection was detected by the exporter.

**Observed gameplay/engine operations:**

- Calls the inherited parent implementation of `Construction Script`.
- Calls the inherited parent implementation of `ActorBeginOverlap`.

## 3. Blueprint Structure

### Implemented Events

- `ReceiveActorBeginOverlap` — Event when this actor overlaps another actor, for example a player walking into a trigger. For events when objects have a blocking collision, for example a player hitting a wall, see 'Hit' events. @note Components on both this and the other Actor must have bGenerateOverlapEvents set to true to generate overlap events.
- `ReceiveBeginPlay` — Event when play begins for this actor.
- `ReceiveTick` — Event called every frame, if ticking is enabled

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

- **Nodes inspected:** 2

**Observed flow:**

- The `Construction Script` function graph contains this observed execution flow: Calls the inherited parent implementation of `Construction Script`.

**Recognised operations:**

- Calls the inherited parent implementation of `Construction Script`.

### EventGraph

- **Nodes inspected:** 4
- **Event entry points:** `BeginPlay`, `ActorBeginOverlap`, `Tick`

**Observed flow:**

- The `BeginPlay` event is the Actor initialization entry point. No outgoing execution connection was detected by the exporter.
- When `ActorBeginOverlap` fires, execution is forwarded to the inherited `ActorBeginOverlap` implementation. The event parameter `then` into `execute`, `OtherActor` is also passed to the parent call.
- The `Tick` event is the per-frame update entry point. No outgoing execution connection was detected by the exporter.

**Recognised operations:**

- Calls the inherited parent implementation of `ActorBeginOverlap`.

## 6. Asset Relationships

### Dependencies

- [BP_Base_PickUps](BP_Base_PickUps.md) — `/Game/SwordGame/GameObjects/PickUps/BP_Base_PickUps`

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
