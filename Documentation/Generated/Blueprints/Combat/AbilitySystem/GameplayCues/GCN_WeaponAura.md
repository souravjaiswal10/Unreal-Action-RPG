# GCN_WeaponAura

**Asset type:** Combat  
**Asset path:** `/Game/SwordGame/AbilitySystem/GameplayCues/GCN_WeaponAura`  
**Direct parent:** `GameplayCueNotify_Actor`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `GCN_WeaponAura` and its visible editor-side structure.

Direct parent class: `GameplayCueNotify_Actor`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **4 graph(s)** and **19 graph node(s)** in this Blueprint.

- The `Construction Script` function graph has an explicit function entry point.
- The `On Become Relevant` function graph contains this observed execution flow: Casts an object to a specific class before using class-specific functionality → Calls `SpawnSystemAttached`.
- The `On Cease Relevant` function graph contains this observed execution flow: Calls `Destroy Component` → Casts an object to a specific class before using class-specific functionality.
- The `BeginPlay` event is the Actor initialization entry point. No outgoing execution connection was detected by the exporter.
- The `ActorBeginOverlap` event is the overlap event entry point. No outgoing execution connection was detected by the exporter.
- The `Tick` event is the per-frame update entry point. No outgoing execution connection was detected by the exporter.

**Observed gameplay/engine operations:**

- Casts an object to a specific class before using class-specific functionality.
- Calls `SpawnSystemAttached`.
- Calls `GetActiveAxeMesh`.
- Calls `Destroy Component`.
- Calls `GetItemMesh`.

## 3. Blueprint Structure

### Implemented Events

- `ReceiveActorBeginOverlap` — Event when this actor overlaps another actor, for example a player walking into a trigger. For events when objects have a blocking collision, for example a player hitting a wall, see 'Hit' events. @note Components on both this and the other Actor must have bGenerateOverlapEvents set to true to generate overlap events.
- `ReceiveBeginPlay` — Event when play begins for this actor.
- `ReceiveTick` — Event called every frame, if ticking is enabled

### Implemented Functions

- `OnRemove`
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

- **Nodes inspected:** 1

**Observed flow:**

- The `Construction Script` function graph has an explicit function entry point.

### WhileActive

- **Nodes inspected:** 7

**Observed flow:**

- The `On Become Relevant` function graph contains this observed execution flow: Casts an object to a specific class before using class-specific functionality → Calls `SpawnSystemAttached`.

**Recognised operations:**

- Casts an object to a specific class before using class-specific functionality.
- Calls `SpawnSystemAttached`.
- Calls `GetActiveAxeMesh`.

### OnRemove

- **Nodes inspected:** 8

**Observed flow:**

- The `On Cease Relevant` function graph contains this observed execution flow: Calls `Destroy Component` → Casts an object to a specific class before using class-specific functionality.

**Recognised operations:**

- Calls `Destroy Component`.
- Casts an object to a specific class before using class-specific functionality.
- Calls `GetItemMesh`.

### EventGraph

- **Nodes inspected:** 3
- **Event entry points:** `BeginPlay`, `ActorBeginOverlap`, `Tick`

**Observed flow:**

- The `BeginPlay` event is the Actor initialization entry point. No outgoing execution connection was detected by the exporter.
- The `ActorBeginOverlap` event is the overlap event entry point. No outgoing execution connection was detected by the exporter.
- The `Tick` event is the per-frame update entry point. No outgoing execution connection was detected by the exporter.

## 6. Asset Relationships

### Dependencies

- *None detected within the scanned project path.*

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
