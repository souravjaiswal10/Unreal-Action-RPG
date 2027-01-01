# GC_Attack_Tertiary_Looping

**Asset type:** Blueprints  
**Asset path:** `/Game/SwordGame/AbilitySystem/GameplayCues/GC_Attack_Tertiary_Looping`  
**Direct parent:** `GameplayCueNotify_Looping`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `GC_Attack_Tertiary_Looping` and its visible editor-side structure.

Direct parent class: `GameplayCueNotify_Looping`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **2 graph(s)** and **5 graph node(s)** in this Blueprint.

- The `Construction Script` function graph has an explicit function entry point.
- The `OnApplication` event is the event entry point (`OnApplication`). No outgoing execution connection was detected by the exporter.
- The `OnLoopingStart` event is the event entry point (`OnLoopingStart`). No outgoing execution connection was detected by the exporter.
- The `OnRecurring` event is the event entry point (`OnRecurring`). No outgoing execution connection was detected by the exporter.
- The `OnRemoval` event is the event entry point (`OnRemoval`). No outgoing execution connection was detected by the exporter.

## 3. Blueprint Structure

### Implemented Events

- `OnApplication` — On Application
- `OnLoopingStart` — On Looping Start
- `OnRecurring` — On Recurring
- `OnRemoval` — On Removal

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

- **Nodes inspected:** 4
- **Event entry points:** `OnApplication`, `OnLoopingStart`, `OnRecurring`, `OnRemoval`

**Observed flow:**

- The `OnApplication` event is the event entry point (`OnApplication`). No outgoing execution connection was detected by the exporter.
- The `OnLoopingStart` event is the event entry point (`OnLoopingStart`). No outgoing execution connection was detected by the exporter.
- The `OnRecurring` event is the event entry point (`OnRecurring`). No outgoing execution connection was detected by the exporter.
- The `OnRemoval` event is the event entry point (`OnRemoval`). No outgoing execution connection was detected by the exporter.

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
