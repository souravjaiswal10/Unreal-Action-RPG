# ABP_Enemy_Paladin

**Asset type:** Characters  
**Asset path:** `/Game/SwordGame/Blueprints/Characters/Enemies/Animations/ABP_Enemy_Paladin`  
**Direct parent:** `AnimInstance`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `ABP_Enemy_Paladin` and its visible editor-side structure.

Direct parent class: `AnimInstance`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **5 graph(s)** and **22 graph node(s)** in this Blueprint.

- The `BlueprintThreadSafeUpdateAnimation` function graph has an explicit function entry point.
- When `BlueprintInitializeAnimation` fires, the observed execution path is: Casts an object to a specific class before using class-specific functionality.
- `AnimNotify_UpdateTranslationTarget` is the animation notification entry point and connects to `Get`.

**Observed gameplay/engine operations:**

- Calls `Vector Length XY`.
- Calls `TryGetPawnOwner`.
- Casts an object to a specific class before using class-specific functionality.
- Calls `SetWarpTarget`.

## 3. Blueprint Structure

### Implemented Events

- `BlueprintInitializeAnimation` — Executed when the Animation is initialized

### Implemented Functions

- `AnimGraph`
- `BlueprintThreadSafeUpdateAnimation`

### Event Dispatchers

- *No Blueprint event dispatchers reported.*

### Blueprint-Added Components

- *No Blueprint-added Simple Construction Script components were returned.*

### Blueprint Variables

- *No custom Blueprint variables reported.*

## 5. Graphs and Behaviour

### AnimGraph

- **Nodes inspected:** 4

*No high-level behaviour was inferred from this graph. Inspect it in Unreal Editor and add a verified implementation note if it contains important logic.*

### Main States

- **Nodes inspected:** 0

*No high-level behaviour was inferred from this graph. Inspect it in Unreal Editor and add a verified implementation note if it contains important logic.*

### Movement

- **Nodes inspected:** 5

*No high-level behaviour was inferred from this graph. Inspect it in Unreal Editor and add a verified implementation note if it contains important logic.*

### BlueprintThreadSafeUpdateAnimation

- **Nodes inspected:** 6

**Observed flow:**

- The `BlueprintThreadSafeUpdateAnimation` function graph has an explicit function entry point.

**Recognised operations:**

- Calls `Vector Length XY`.

### EventGraph

- **Nodes inspected:** 7
- **Event entry points:** `BlueprintInitializeAnimation`, `AnimNotify_UpdateTranslationTarget`

**Observed flow:**

- When `BlueprintInitializeAnimation` fires, the observed execution path is: Casts an object to a specific class before using class-specific functionality.
- `AnimNotify_UpdateTranslationTarget` is the animation notification entry point and connects to `Get`.

**Recognised operations:**

- Calls `TryGetPawnOwner`.
- Casts an object to a specific class before using class-specific functionality.
- Calls `SetWarpTarget`.

## 6. Asset Relationships

### Dependencies

- `/Game/SwordGame/Blueprints/Characters/Enemies/Animations/AnimMontages/BlendSpaces/BS_1D_Paladin`
- `/Game/SwordGame/Blueprints/Characters/Enemies/Animations/AnimMontages/BlendSpaces/BS_Paladin`

### Referencers

- [BP_Enemy_Paladin](../BP_Enemy_Paladin.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Enemy_Paladin`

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
