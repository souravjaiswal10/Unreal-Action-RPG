# BP_Base_Breakable

**Asset type:** Blueprints  
**Asset path:** `/Game/SwordGame/Blueprints/Breakables/BP_Base_Breakable`  
**Direct parent:** `BreakableActors`  

> Generated from Unreal Editor asset metadata. Behaviour summaries describe graph structures and node operations detected by the exporter; verify them against the Blueprint before treating them as a complete gameplay specification.

---

## 1. Asset Overview

This page documents the Blueprint asset `BP_Base_Breakable` and its visible editor-side structure.

Direct parent class: `BreakableActors`. This is reported from the Blueprint class metadata.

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

- [BP_Treasure_Bracelett](../Items/PickUps/BP_Treasure_Bracelett.md) — `/Game/SwordGame/Blueprints/Items/PickUps/BP_Treasure_Bracelett`
- [BP_Treasure_Emerald](../Items/PickUps/BP_Treasure_Emerald.md) — `/Game/SwordGame/Blueprints/Items/PickUps/BP_Treasure_Emerald`
- [BP_Treasure_Gold](../Items/PickUps/BP_Treasure_Gold.md) — `/Game/SwordGame/Blueprints/Items/PickUps/BP_Treasure_Gold`
- [BP_Treasure_Ruby](../Items/PickUps/BP_Treasure_Ruby.md) — `/Game/SwordGame/Blueprints/Items/PickUps/BP_Treasure_Ruby`
- [BP_Treasure_Sapphire](../Items/PickUps/BP_Treasure_Sapphire.md) — `/Game/SwordGame/Blueprints/Items/PickUps/BP_Treasure_Sapphire`
- [BP_Treasure_SoulStone](../Items/PickUps/BP_Treasure_SoulStone.md) — `/Game/SwordGame/Blueprints/Items/PickUps/BP_Treasure_SoulStone`
- [BP_Treasure_Statue](../Items/PickUps/BP_Treasure_Statue.md) — `/Game/SwordGame/Blueprints/Items/PickUps/BP_Treasure_Statue`
- `/Game/SwordGame/GameObjects/Mesh/Destructibles/GC_SM_ClayPot_02`

### Referencers

- `/Game/SwordGame/Blueprints/Breakables/BP_Breakable`
- [BP_Breakable_Pot](BP_Breakable_Pot.md) — `/Game/SwordGame/Blueprints/Breakables/BP_Breakable_Pot`
- [BP_Breakable_Pot_2](BP_Breakable_Pot_2.md) — `/Game/SwordGame/Blueprints/Breakables/BP_Breakable_Pot_2`
- [BP_Breakable_Pot_3](BP_Breakable_Pot_3.md) — `/Game/SwordGame/Blueprints/Breakables/BP_Breakable_Pot_3`
- [BP_Breakable_Pot_4](BP_Breakable_Pot_4.md) — `/Game/SwordGame/Blueprints/Breakables/BP_Breakable_Pot_4`
- [BP_Breakable_Pot_5](BP_Breakable_Pot_5.md) — `/Game/SwordGame/Blueprints/Breakables/BP_Breakable_Pot_5`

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
