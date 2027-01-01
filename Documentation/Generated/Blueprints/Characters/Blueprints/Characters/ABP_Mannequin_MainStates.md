# ABP_Mannequin_MainStates

**Asset type:** Characters  
**Asset path:** `/Game/SwordGame/Blueprints/Characters/ABP_Mannequin_MainStates`  
**Direct parent:** `AnimInstance`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `ABP_Mannequin_MainStates` and its visible editor-side structure.

Direct parent class: `AnimInstance`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **14 graph(s)** and **41 graph node(s)** in this Blueprint.

- The `BlueprintUpdateAnimation` event is the event entry point (`BlueprintUpdateAnimation`). No outgoing execution connection was detected by the exporter.

**Observed gameplay/engine operations:**

- Calls `NOT Boolean`.
- Calls `TryGetPawnOwner`.

## 3. Blueprint Structure

### Implemented Events

- `BlueprintUpdateAnimation` — Executed when the Animation is updated

### Implemented Functions

- `AnimGraph`

### Event Dispatchers

- *No Blueprint event dispatchers reported.*

### Blueprint-Added Components

- *No Blueprint-added Simple Construction Script components were returned.*

### Blueprint Variables

- *No custom Blueprint variables reported.*

## 5. Graphs and Behaviour

### AnimGraph

- **Nodes inspected:** 6

*No high-level behaviour was inferred from this graph. Inspect it in Unreal Editor and add a verified implementation note if it contains important logic.*

### Ground Locomotion

- **Nodes inspected:** 0

*No high-level behaviour was inferred from this graph. Inspect it in Unreal Editor and add a verified implementation note if it contains important logic.*

### Idle

- **Nodes inspected:** 7

*No high-level behaviour was inferred from this graph. Inspect it in Unreal Editor and add a verified implementation note if it contains important logic.*

### Run

- **Nodes inspected:** 6

*No high-level behaviour was inferred from this graph. Inspect it in Unreal Editor and add a verified implementation note if it contains important logic.*

### Transition

- **Nodes inspected:** 3

*No high-level behaviour was inferred from this graph. Inspect it in Unreal Editor and add a verified implementation note if it contains important logic.*

### Transition

- **Nodes inspected:** 3

*No high-level behaviour was inferred from this graph. Inspect it in Unreal Editor and add a verified implementation note if it contains important logic.*

### Main States

- **Nodes inspected:** 0

*No high-level behaviour was inferred from this graph. Inspect it in Unreal Editor and add a verified implementation note if it contains important logic.*

### On Ground

- **Nodes inspected:** 2

*No high-level behaviour was inferred from this graph. Inspect it in Unreal Editor and add a verified implementation note if it contains important logic.*

### In Air

- **Nodes inspected:** 4

*No high-level behaviour was inferred from this graph. Inspect it in Unreal Editor and add a verified implementation note if it contains important logic.*

### Transition

- **Nodes inspected:** 2

*No high-level behaviour was inferred from this graph. Inspect it in Unreal Editor and add a verified implementation note if it contains important logic.*

### Land

- **Nodes inspected:** 2

*No high-level behaviour was inferred from this graph. Inspect it in Unreal Editor and add a verified implementation note if it contains important logic.*

### Transition

- **Nodes inspected:** 3

**Recognised operations:**

- Calls `NOT Boolean`.

### Transition

- **Nodes inspected:** 1

*No high-level behaviour was inferred from this graph. Inspect it in Unreal Editor and add a verified implementation note if it contains important logic.*

### EventGraph

- **Nodes inspected:** 2
- **Event entry points:** `BlueprintUpdateAnimation`

**Observed flow:**

- The `BlueprintUpdateAnimation` event is the event entry point (`BlueprintUpdateAnimation`). No outgoing execution connection was detected by the exporter.

**Recognised operations:**

- Calls `TryGetPawnOwner`.

## 6. Asset Relationships

### Dependencies

- `/Game/SwordGame/Blueprints/Characters/Animations/RTG_Standing_Idle`
- `/Game/SwordGame/Blueprints/Characters/Animations/RTG_Standing_Run_Forward`
- `/Game/SwordGame/Blueprints/Characters/Animations/RTG_Standing_Walk_Forward`

### Referencers

- [ABP_Mannequin](ABP_Mannequin.md) — `/Game/SwordGame/Blueprints/Characters/ABP_Mannequin`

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
