# BP_FieldSystem

**Asset type:** Blueprints  
**Asset path:** `/Game/SwordGame/Blueprints/FieldSystems/BP_FieldSystem`  
**Direct parent:** `FieldSystemActor`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `BP_FieldSystem` and its visible editor-side structure.

Direct parent class: `FieldSystemActor`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **2 graph(s)** and **12 graph node(s)** in this Blueprint.

- The `Construction Script` function graph has an explicit function entry point.
- When `BeginPlay` fires, the observed execution path is: Calls `Add Transient Field`.

**Observed gameplay/engine operations:**

- Calls `Add Transient Field`.
- Calls `Set Radial Falloff`.
- Calls `Get Actor Location`.
- Calls `SetRadialVector`.

## 3. Blueprint Structure

### Implemented Events

- `ReceiveBeginPlay` — Event when play begins for this actor.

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

- **Nodes inspected:** 11
- **Event entry points:** `BeginPlay`

**Observed flow:**

- When `BeginPlay` fires, the observed execution path is: Calls `Add Transient Field`.

**Recognised operations:**

- Calls `Add Transient Field`.
- Calls `Set Radial Falloff`.
- Calls `Get Actor Location`.
- Calls `SetRadialVector`.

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
