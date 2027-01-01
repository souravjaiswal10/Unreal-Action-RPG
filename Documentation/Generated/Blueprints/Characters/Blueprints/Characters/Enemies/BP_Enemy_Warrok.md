# BP_Enemy_Warrok

**Asset type:** Characters  
**Asset path:** `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Enemy_Warrok`  
**Direct parent:** `BP_Base_Enemy_C`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `BP_Enemy_Warrok` and its visible editor-side structure.

Blueprint child of `BP_Base_Enemy_C` (parent asset: `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Base_Enemy`).

Parent Blueprint documentation: [BP_Base_Enemy](BP_Base_Enemy.md)

## 2. Implementation Summary

The exporter found **2 graph(s)** and **4 graph node(s)** in this Blueprint.

- The `Construction Script` function graph has an explicit function entry point.
- The `BeginPlay` event is the Actor initialization entry point. No outgoing execution connection was detected by the exporter.
- The `ActorBeginOverlap` event is the overlap event entry point. No outgoing execution connection was detected by the exporter.
- The `Tick` event is the per-frame update entry point. No outgoing execution connection was detected by the exporter.

## 3. Blueprint Structure

### Implemented Events

- `ReceiveActorBeginOverlap` — Event when this actor overlaps another actor, for example a player walking into a trigger. For events when objects have a blocking collision, for example a player hitting a wall, see 'Hit' events. @note Components on both this and the other Actor must have bGenerateOverlapEvents set to true to generate overlap events.
- `ReceiveBeginPlay` — Event when play begins for this actor.
- `ReceiveTick` — Event called every frame, if ticking is enabled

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

- **Nodes inspected:** 3
- **Event entry points:** `BeginPlay`, `ActorBeginOverlap`, `Tick`

**Observed flow:**

- The `BeginPlay` event is the Actor initialization entry point. No outgoing execution connection was detected by the exporter.
- The `ActorBeginOverlap` event is the overlap event entry point. No outgoing execution connection was detected by the exporter.
- The `Tick` event is the per-frame update entry point. No outgoing execution connection was detected by the exporter.

## 6. Asset Relationships

### Dependencies

- [GA_Attack_Ability_Warrok](../../../../Abilities/AbilitySystem/Abilities/EnemyAbilities/Attack/GA_Attack_Ability_Warrok.md) — `/Game/SwordGame/AbilitySystem/Abilities/EnemyAbilities/Attack/GA_Attack_Ability_Warrok`
- [GA_Death_Ability_Warrok](../../../../Abilities/AbilitySystem/Abilities/EnemyAbilities/Death/GA_Death_Ability_Warrok.md) — `/Game/SwordGame/AbilitySystem/Abilities/EnemyAbilities/Death/GA_Death_Ability_Warrok`
- [GA_SearchForTargets](../../../../Abilities/AbilitySystem/Abilities/EnemyAbilities/GA_SearchForTargets.md) — `/Game/SwordGame/AbilitySystem/Abilities/EnemyAbilities/GA_SearchForTargets`
- [GA_HitReact_Ability_Warrok](../../../../Abilities/AbilitySystem/Abilities/EnemyAbilities/HitReact/GA_HitReact_Ability_Warrok.md) — `/Game/SwordGame/AbilitySystem/Abilities/EnemyAbilities/HitReact/GA_HitReact_Ability_Warrok`
- [GA_ListenForHealthChange](../../../../Abilities/AbilitySystem/Abilities/GA_ListenForHealthChange.md) — `/Game/SwordGame/AbilitySystem/Abilities/GA_ListenForHealthChange`
- [ABP_Enemy_Warrok](Animations/ABP_Enemy_Warrok.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/Animations/ABP_Enemy_Warrok`
- `/Game/SwordGame/Blueprints/Characters/Enemies/Animations/AnimMontages/HitReact/AM_HitReact_Warrok`
- [BP_Base_Enemy](BP_Base_Enemy.md) — `/Game/SwordGame/Blueprints/Characters/Enemies/BP_Base_Enemy`
- [BP_Weapon_1a](../../../../Combat/Blueprints/Items/Weapons/BP_Weapon_1a.md) — `/Game/SwordGame/Blueprints/Items/Weapons/BP_Weapon_1a`
- [BP_WidgetComponent](../../../../UI/Blueprints/UI/BP_WidgetComponent.md) — `/Game/SwordGame/Blueprints/UI/BP_WidgetComponent`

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
