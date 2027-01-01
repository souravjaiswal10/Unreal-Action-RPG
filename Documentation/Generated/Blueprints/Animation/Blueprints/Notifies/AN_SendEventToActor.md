# AN_SendEventToActor

**Asset type:** Animation  
**Asset path:** `/Game/SwordGame/Blueprints/Notifies/AN_SendEventToActor`  
**Direct parent:** `AnimNotify`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `AN_SendEventToActor` and its visible editor-side structure.

Direct parent class: `AnimNotify`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **1 graph(s)** and **14 graph node(s)** in this Blueprint.

- The `Received_Notify` function graph has an explicit function entry point.
- From **Is Valid**: Calls `SendGameplayEventToActor`.

**Observed gameplay/engine operations:**

- Calls `GetOwner`.
- Calls `GetAbilitySystemComponent`.
- Calls `SendGameplayEventToActor`.
- Calls `GetDisplayName`.
- Calls `PrintString`.
- Calls `GetDebugStringFromGameplayTag`.

## 3. Blueprint Structure

### Implemented Events

- *No implemented Blueprint events reported by the editor API.*

### Implemented Functions

- `Received_Notify`

### Event Dispatchers

- *No Blueprint event dispatchers reported.*

### Blueprint-Added Components

- *No Blueprint-added Simple Construction Script components were returned.*

### Blueprint Variables

- *No custom Blueprint variables reported.*

## 5. Graphs and Behaviour

### Received_Notify

- **Nodes inspected:** 14

**Observed flow:**

- The `Received_Notify` function graph has an explicit function entry point.
- From **Is Valid**: Calls `SendGameplayEventToActor`.

**Recognised operations:**

- Calls `GetOwner`.
- Calls `GetAbilitySystemComponent`.
- Calls `SendGameplayEventToActor`.
- Calls `GetDisplayName`.
- Calls `PrintString`.
- Calls `GetDebugStringFromGameplayTag`.

## 6. Asset Relationships

### Dependencies

- *None detected within the scanned project path.*

### Referencers

- `/Game/SwordGame/Blueprints/Characters/Animations/AnimMontages/AM_Attack`
- `/Game/SwordGame/Blueprints/Characters/Animations/AnimMontages/AM_Attack_Secondary`
- `/Game/SwordGame/Blueprints/Characters/Animations/AnimMontages/AM_Attack_Secondary_02`
- `/Game/SwordGame/Blueprints/Characters/Animations/AnimMontages/AM_Equip`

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
