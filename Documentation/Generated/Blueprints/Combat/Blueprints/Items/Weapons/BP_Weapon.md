# BP_Weapon

**Asset type:** Combat  
**Asset path:** `/Game/SwordGame/Blueprints/Items/Weapons/BP_Weapon`  
**Direct parent:** `Weapon`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `BP_Weapon` and its visible editor-side structure.

Direct parent class: `Weapon`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **3 graph(s)** and **3 graph node(s)** in this Blueprint.

- The `Construction Script` function graph has an explicit function entry point.
- The `CreateFields` function graph has an explicit function entry point.

## 3. Blueprint Structure

### Implemented Events

- *No implemented Blueprint events reported by the editor API.*

### Implemented Functions

- `CreateFields`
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

### CreateFields

- **Nodes inspected:** 2

**Observed flow:**

- The `CreateFields` function graph has an explicit function entry point.

### EventGraph

- **Nodes inspected:** 0

*No high-level behaviour was inferred from this graph. Inspect it in Unreal Editor and add a verified implementation note if it contains important logic.*

## 6. Asset Relationships

### Dependencies

- *None detected within the scanned project path.*

### Referencers

- [BP_Weapon_1a](BP_Weapon_1a.md) — `/Game/SwordGame/Blueprints/Items/Weapons/BP_Weapon_1a`
- [BP_Weapon_1d](BP_Weapon_1d.md) — `/Game/SwordGame/Blueprints/Items/Weapons/BP_Weapon_1d`
- [BP_Weapon_Axe](BP_Weapon_Axe.md) — `/Game/SwordGame/Blueprints/Items/Weapons/BP_Weapon_Axe`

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
