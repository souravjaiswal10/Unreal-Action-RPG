# ABP_Mannequin

**Asset type:** Characters  
**Asset path:** `/Game/SwordGame/Blueprints/Characters/ABP_Mannequin`  
**Direct parent:** `PlayerAnimInstance`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `ABP_Mannequin` and its visible editor-side structure.

Direct parent class: `PlayerAnimInstance`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **3 graph(s)** and **35 graph node(s)** in this Blueprint.

- The `BlueprintThreadSafeUpdateAnimation` function graph has an explicit function entry point.
- The `BlueprintUpdateAnimation` event is the event entry point (`BlueprintUpdateAnimation`). No outgoing execution connection was detected by the exporter.
- The `BlueprintInitializeAnimation` event is the event entry point (`BlueprintInitializeAnimation`). No outgoing execution connection was detected by the exporter.
- When `AnimNotify_Disarm` fires, the observed execution path is: Calls `Disarm`.
- When `AnimNotify_Arm` fires, the observed execution path is: Calls `Arm`.
- When `AnimNotify_FinishEquipping` fires, the observed execution path is: Calls `FinishEquipping`.
- When `AnimNotify_EnableBoxCollision` fires, the observed execution path is: Calls `SetWeaponCollisionEnabled`.
- When `AnimNotify_DisableBoxCollision` fires, the observed execution path is: Calls `SetWeaponCollisionEnabled`.

**Observed gameplay/engine operations:**

- Calls `TryGetPawnOwner`.
- Casts an object to a specific class before using class-specific functionality.
- Calls `Vector Length XY`.
- Calls `Disarm`.
- Calls `Arm`.
- Calls `FinishEquipping`.
- Calls `SetWeaponCollisionEnabled`.

## 3. Blueprint Structure

### Implemented Events

- `BlueprintInitializeAnimation` — Executed when the Animation is initialized
- `BlueprintUpdateAnimation` — Executed when the Animation is updated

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

- **Nodes inspected:** 6

*No high-level behaviour was inferred from this graph. Inspect it in Unreal Editor and add a verified implementation note if it contains important logic.*

### BlueprintThreadSafeUpdateAnimation

- **Nodes inspected:** 1

**Observed flow:**

- The `BlueprintThreadSafeUpdateAnimation` function graph has an explicit function entry point.

### EventGraph

- **Nodes inspected:** 28
- **Event entry points:** `BlueprintUpdateAnimation`, `BlueprintInitializeAnimation`, `AnimNotify_Disarm`, `AnimNotify_Arm`, `AnimNotify_FinishEquipping`, `AnimNotify_EnableBoxCollision`, `AnimNotify_DisableBoxCollision`

**Observed flow:**

- The `BlueprintUpdateAnimation` event is the event entry point (`BlueprintUpdateAnimation`). No outgoing execution connection was detected by the exporter.
- The `BlueprintInitializeAnimation` event is the event entry point (`BlueprintInitializeAnimation`). No outgoing execution connection was detected by the exporter.
- When `AnimNotify_Disarm` fires, the observed execution path is: Calls `Disarm`.
- When `AnimNotify_Arm` fires, the observed execution path is: Calls `Arm`.
- When `AnimNotify_FinishEquipping` fires, the observed execution path is: Calls `FinishEquipping`.
- When `AnimNotify_EnableBoxCollision` fires, the observed execution path is: Calls `SetWeaponCollisionEnabled`.
- When `AnimNotify_DisableBoxCollision` fires, the observed execution path is: Calls `SetWeaponCollisionEnabled`.

**Recognised operations:**

- Calls `TryGetPawnOwner`.
- Casts an object to a specific class before using class-specific functionality.
- Calls `Vector Length XY`.
- Calls `Disarm`.
- Calls `Arm`.
- Calls `FinishEquipping`.
- Calls `SetWeaponCollisionEnabled`.

**Blueprint graph comments:**

- Initialize Character and movement component
- Update Animation each frame

## 6. Asset Relationships

### Dependencies

- [ABP_Mannequin_IK](ABP_Mannequin_IK.md) — `/Game/SwordGame/Blueprints/Characters/ABP_Mannequin_IK`
- [ABP_Mannequin_MainStates](ABP_Mannequin_MainStates.md) — `/Game/SwordGame/Blueprints/Characters/ABP_Mannequin_MainStates`
- [BP_PlayerCharacter](BP_PlayerCharacter.md) — `/Game/SwordGame/Blueprints/Characters/BP_PlayerCharacter`

### Referencers

- [BP_PlayerCharacter](BP_PlayerCharacter.md) — `/Game/SwordGame/Blueprints/Characters/BP_PlayerCharacter`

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
