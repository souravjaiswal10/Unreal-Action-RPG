# BP_Mana_PickUp

**Asset type:** Blueprints  
**Asset path:** `/Game/SwordGame/GameObjects/PickUps/BP_Mana_PickUp`  
**Direct parent:** `BP_Base_PickUps_C`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `BP_Mana_PickUp` and its visible editor-side structure.

Blueprint child of `BP_Base_PickUps_C` (parent asset: `/Game/SwordGame/GameObjects/PickUps/BP_Base_PickUps`).

Parent Blueprint documentation: [BP_Base_PickUps](BP_Base_PickUps.md)

## 2. Implementation Summary

The exporter found **2 graph(s)** and **1 graph node(s)** in this Blueprint.

- The `Construction Script` function graph has an explicit function entry point.

## 3. Blueprint Structure

### Implemented Events

- *No implemented Blueprint events reported by the editor API.*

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

- **Nodes inspected:** 0

*No high-level behaviour was inferred from this graph. Inspect it in Unreal Editor and add a verified implementation note if it contains important logic.*

## 6. Asset Relationships

### Dependencies

- [GE_AddMana](../../../Effects/AbilitySystem/GameplayEffects/Player/GE_AddMana.md) — `/Game/SwordGame/AbilitySystem/GameplayEffects/Player/GE_AddMana`
- [BP_Base_PickUps](BP_Base_PickUps.md) — `/Game/SwordGame/GameObjects/PickUps/BP_Base_PickUps`

### Referencers

- [BP_Base_Enemy](../../../Characters/Blueprints/Characters/Enemies/BP_Base_Enemy.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Base_Enemy`
- `/Game/SwordGame/GameObjects/BP_Mana_PickUp`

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
