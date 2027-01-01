# BP_Projectile

**Asset type:** Blueprints  
**Asset path:** `/Game/SwordGame/GameObjects/BP_Projectile`  
**Direct parent:** `Projectile`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `BP_Projectile` and its visible editor-side structure.

Direct parent class: `Projectile`. This is reported from the Blueprint class metadata.

## 2. Implementation Summary

The exporter found **2 graph(s)** and **10 graph node(s)** in this Blueprint.

- The `Construction Script` function graph has an explicit function entry point.
- When `BeginPlay` fires, the observed execution path is: Calls `SpawnEmitterAtLocation`.
- When `SpawnImpactEffects` fires, the observed execution path is: Calls `SpawnEmitterAtLocation`.

**Observed gameplay/engine operations:**

- Calls `SpawnEmitterAtLocation`.
- Calls `Get World Location`.
- Calls `Get World Rotation`.

## 3. Blueprint Structure

### Implemented Events

- `ReceiveBeginPlay` — Event when play begins for this actor.
- `SpawnImpactEffects` — Blueprint hook for playing projectile impact effects.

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

- **Nodes inspected:** 9
- **Event entry points:** `BeginPlay`, `SpawnImpactEffects`

**Observed flow:**

- When `BeginPlay` fires, the observed execution path is: Calls `SpawnEmitterAtLocation`.
- When `SpawnImpactEffects` fires, the observed execution path is: Calls `SpawnEmitterAtLocation`.

**Recognised operations:**

- Calls `SpawnEmitterAtLocation`.
- Calls `Get World Location`.
- Calls `Get World Rotation`.

## 6. Asset Relationships

### Dependencies

- [GE_Enemy_Damage_Ranged](../../Effects/AbilitySystem/GameplayEffects/Enemy/GE_Enemy_Damage_Ranged.md) — `/Game/SwordGame/AbilitySystem/GameplayEffects/Enemy/GE_Enemy_Damage_Ranged`
- `/Game/SwordGame/GameObjects/Mesh/SM_Projectile_01`

### Referencers

- [GA_Attack_Ability_Ranged](../../Abilities/AbilitySystem/Abilities/EnemyAbilities/Attack/GA_Attack_Ability_Ranged.md) — `/Game/SwordGame/AbilitySystem/Abilities/EnemyAbilities/Attack/GA_Attack_Ability_Ranged`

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
