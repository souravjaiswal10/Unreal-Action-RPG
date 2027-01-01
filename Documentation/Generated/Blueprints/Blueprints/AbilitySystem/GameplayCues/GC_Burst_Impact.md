# GC_Burst_Impact

**Asset type:** Blueprints  
**Asset path:** `/Game/SwordGame/AbilitySystem/GameplayCues/GC_Burst_Impact`  
**Direct parent:** `GameplayCueNotify_Burst`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `GC_Burst_Impact` and its visible editor-side structure.

Direct parent class: `GameplayCueNotify_Burst`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **2 graph(s)** and **8 graph node(s)** in this Blueprint.

- The `OnBurst` function graph contains this observed execution flow: Casts an object to a specific class before using class-specific functionality.
- From **then**: Calls `SpawnEmitterAtLocation`.

**Observed gameplay/engine operations:**

- Calls `BreakGameplayCueParameters`.
- Casts an object to a specific class before using class-specific functionality.
- Calls `SpawnEmitterAtLocation`.
- Handles a hit event.

## 3. Blueprint Structure

### Implemented Events

- *No implemented Blueprint events reported by the editor API.*

### Implemented Functions

- `OnBurst`

### Event Dispatchers

- *No Blueprint event dispatchers reported.*

### Blueprint-Added Components

- *No Blueprint-added Simple Construction Script components were returned.*

### Blueprint Variables

- *No custom Blueprint variables reported.*

## 5. Graphs and Behaviour

### OnBurst

- **Nodes inspected:** 8

**Observed flow:**

- The `OnBurst` function graph contains this observed execution flow: Casts an object to a specific class before using class-specific functionality.
- From **then**: Calls `SpawnEmitterAtLocation`.

**Recognised operations:**

- Calls `BreakGameplayCueParameters`.
- Casts an object to a specific class before using class-specific functionality.
- Calls `SpawnEmitterAtLocation`.
- Handles a hit event.

### EventGraph

- **Nodes inspected:** 0

*No high-level behaviour was inferred from this graph. Inspect it in Unreal Editor and add a verified implementation note if it contains important logic.*

## 6. Asset Relationships

### Dependencies

- [BP_Death_CameraShake](../../FX/BP_Death_CameraShake.md) — `/Game/SwordGame/FX/BP_Death_CameraShake`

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
