# AN_Paladin_Attack

**Asset type:** Animation  
**Asset path:** `/Game/SwordGame/Blueprints/Notifies/AN_Paladin_Attack`  
**Direct parent:** `AnimNotifyStatePaladin`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `AN_Paladin_Attack` and its visible editor-side structure.

Direct parent class: `AnimNotifyStatePaladin`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **3 graph(s)** and **62 graph node(s)** in this Blueprint.

- The `Received_NotifyTick` function graph has an explicit function entry point.
- The `BP_PerformSphereTrace` function graph has an explicit function entry point.
- From **then_1**: Performs a collision trace for hit detection.
- The `BP_SendEventToActors` function graph contains this observed execution flow: Handles a hit event.
- From **then_1**: Handles a hit event → Casts an object to a specific class before using class-specific functionality → Calls `SendGameplayEventToActor`.

**Observed gameplay/engine operations:**

- Calls `GetOwner`.
- Calls `BP_PerformSphereTrace`.
- Calls `BP_SendEventToActors`.
- Calls `GetSocketTransform`.
- Calls `GetForwardVector`.
- Performs a collision trace for hit detection.
- Handles a hit event.
- Casts an object to a specific class before using class-specific functionality.
- Calls `SendGameplayEventToActor`.
- Calls `GetAbilitySystemComponent`.
- Calls `MakeEffectContext`.

## 3. Blueprint Structure

### Implemented Events

- *No implemented Blueprint events reported by the editor API.*

### Implemented Functions

- `BP_PerformSphereTrace`
- `BP_SendEventToActors`
- `Received_NotifyTick`

### Event Dispatchers

- *No Blueprint event dispatchers reported.*

### Blueprint-Added Components

- *No Blueprint-added Simple Construction Script components were returned.*

### Blueprint Variables

- *No custom Blueprint variables reported.*

## 5. Graphs and Behaviour

### Received_NotifyTick

- **Nodes inspected:** 12

**Observed flow:**

- The `Received_NotifyTick` function graph has an explicit function entry point.

**Recognised operations:**

- Calls `GetOwner`.
- Calls `BP_PerformSphereTrace`.
- Calls `BP_SendEventToActors`.

**Blueprint graph comments:**

- Check for validity of Mesh and Owner

### BP_PerformSphereTrace

- **Nodes inspected:** 23

**Observed flow:**

- The `BP_PerformSphereTrace` function graph has an explicit function entry point.
- From **then_1**: Performs a collision trace for hit detection.

**Recognised operations:**

- Calls `GetSocketTransform`.
- Calls `GetForwardVector`.
- Performs a collision trace for hit detection.
- Calls `GetOwner`.

**Blueprint graph comments:**

- Cache Start and End

### BP_SendEventToActors

- **Nodes inspected:** 27

**Observed flow:**

- The `BP_SendEventToActors` function graph contains this observed execution flow: Handles a hit event.
- From **then_1**: Handles a hit event → Casts an object to a specific class before using class-specific functionality → Calls `SendGameplayEventToActor`.

**Recognised operations:**

- Handles a hit event.
- Casts an object to a specific class before using class-specific functionality.
- Calls `GetOwner`.
- Calls `SendGameplayEventToActor`.
- Calls `GetAbilitySystemComponent`.
- Calls `MakeEffectContext`.

## 6. Asset Relationships

### Dependencies

- *None detected within the scanned project path.*

### Referencers

- `/Game/SwordGame/Blueprints/Characters/Enemies/Animations/AnimMontages/Attack/Paladin/AM_Attack_Paladin`
- `/Game/SwordGame/Blueprints/Characters/Enemies/Animations/AnimMontages/Attack/Paladin/AM_Attack_Paladin_Combo_02`
- `/Game/SwordGame/Blueprints/Characters/Enemies/Animations/AnimMontages/Attack/Paladin/AM_Attack_Paladin_Combo_03`
- `/Game/SwordGame/Blueprints/Characters/Enemies/Animations/AnimMontages/Attack/Paladin/AM_RootMotion_1`
- `/Game/SwordGame/Blueprints/Characters/Enemies/Animations/AnimMontages/Attack/Paladin/AM_RootMotion_2`
- `/Game/SwordGame/Blueprints/Characters/Enemies/Animations/AnimMontages/Attack/Paladin/AM_RootMotion_3`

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
